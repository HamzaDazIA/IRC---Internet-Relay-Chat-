# IRC Server — Memory Management & Segfault Audit (v2)

Full line-by-line code review performed on every source file.  
**Date:** February 14, 2026  
**Files reviewed:** `Server.cpp`, `Server.hpp`, `Client.cpp`, `Client.hpp`, `Command.cpp`, `Command.hpp`, `Nick.cpp`, `Pass.cpp`, `User.cpp`, `help.cpp`, `help.hpp`, `errorServer.hpp`, `main.cpp`

---

## Summary

| #  | Severity              | Type              | File                              | Line(s)   | Status          |
|----|-----------------------|-------------------|-----------------------------------|-----------|-----------------|
| 1  | ~~SEGFAULT~~          | ~~UB / Crash~~    | `Server/Server.cpp`               | 328       | **FIXED**       |
| 2  | ~~FD LEAK~~           | ~~Resource Leak~~ | `Server/Server.cpp`               | 13        | **FIXED**       |
| 3  | **FD LEAK**           | Resource Leak     | `Server/Server.cpp`               | 87        | **Must Fix**    |
| 4  | **FRAGILE**           | Iterator Danger   | `Server/Server.cpp`               | 317–345   | Should Fix      |
| 5  | **DOUBLE CLOSE**      | FD Corruption     | `Server/Server.cpp`               | 14, 338   | Should Fix      |
| 6  | **MINOR**             | Partial send      | Multiple files                    | —         | Optional        |
| 7  | **MINOR**             | Missing return     | `Server/main.cpp`                | 30        | Optional        |
| 8  | **MINOR**             | Unhandled err code| `Server/Server.cpp`               | 247–260   | Optional        |
| 9  | **OK**                | No heap leaks     | All files                         | —         | No Action       |
| 10 | **OK (fragile)**      | Raw pointers      | `Server/Server.hpp`               | 42        | Caution         |

---

## FIXED Issues

### ~~Issue #1~~ — `clients.erase(it)` when `it == end()` — **FIXED**

Previously `clients.erase(it)` was called outside the `if (it != clients.end())` block, causing undefined behavior. Now correctly placed inside the `if` block at line 330. **No longer a problem.**

### ~~Issue #2~~ — Empty `~Server()` destructor — **FIXED**

Destructor now closes all file descriptors in the `fds` vector:

```cpp
Server::~Server(){
    for (size_t i = 0; i < fds.size(); i++)
        close(fds[i].fd);
}
```

`server_fd` is added to `this->fds` before the poll loop, so the destructor correctly cleans up all FDs (server + clients) on any exception. **No leak here.**

---

## Remaining Issues

### Issue #3 — FD LEAK: `newClient_fd` leaked if `fd_to_NonBlocking()` throws

**File:** `Server/Server.cpp`, lines 82–87  
**Severity:** HIGH — file descriptor leak on error path

```cpp
int newClient_fd = accept(server_fd, (sockaddr *)&newClient, &clientlen);
// ...
if (newClient_fd == FAILED) { throw ...; }
this->fd_to_NonBlocking(newClient_fd);  // <-- if this throws, newClient_fd leaks
```

`fd_to_NonBlocking()` calls `fcntl()` and throws `std::runtime_error` on failure. If it throws, `newClient_fd` has been accepted but is **never closed** and is **not yet** in the `fds` vector, so the destructor won't clean it up either.

**Fix:**

```cpp
int newClient_fd = accept(server_fd, (sockaddr *)&newClient, &clientlen);
if (newClient_fd == FAILED)
    throw std::runtime_error("Error ACCEPT: FAILED accept");

try {
    this->fd_to_NonBlocking(newClient_fd);
} catch (...) {
    close(newClient_fd);
    throw;
}
```

---

### Issue #4 — FRAGILE: Erasing from `fds` vector during index-based iteration

**File:** `Server/Server.cpp`, lines 317–345  
**Severity:** MEDIUM — works correctly now but fragile

```cpp
for (size_t i = 0; i < this->fds.size(); i++)
{
    // ... inside catch(-1):
    this->fds.erase(p_it);
    i--;  // Adjust index after erasure
    break;
}
```

This works because of the `break` and `i--`, but it is fragile:

1. If the `break` is ever removed, you get an infinite loop or out-of-bounds access.
2. After `fds.erase(p_it)`, `this->fds[i]` now refers to a different element. The `i--` + outer `i++` cancels out to re-examine position `i`, which is correct — but only because nothing accesses `fds[i]` again between the erase and the `break`.
3. If multiple clients disconnect in the same poll cycle, only the first one in iteration order is processed per cycle. Others will be handled in the next `poll()` iteration, which works but adds latency.

**Recommendation:** Save the fd before erasing, or collect disconnections and process after the loop:

```cpp
std::vector<int> to_disconnect;
for (size_t i = 0; i < this->fds.size(); i++)
{
    // ... on disconnect:
    to_disconnect.push_back(this->fds[i].fd);
}
// After the loop, close and erase each collected fd
for (size_t j = 0; j < to_disconnect.size(); j++)
{
    // cleanup logic here
}
```

---

### Issue #5 — DOUBLE CLOSE: Destructor + disconnect handler both close the same FD

**File:** `Server/Server.cpp`, lines 14 + 338  
**Severity:** MEDIUM — potential double-close / fd reuse corruption

When a client disconnects:
1. Line 338: `close(p_it->fd)` closes the fd
2. Line 339: `this->fds.erase(p_it)` removes it from fds

This is correct **during normal operation**. However, consider this scenario:
- Client disconnects → fd is closed and erased from `fds` (lines 338–339)
- Later an exception propagates and the `Server` destructor runs
- The destructor iterates `fds` and tries to close all remaining fds — this is fine because the erased fd is gone

**But**: If the disconnect handler closes the fd (line 338) but then the `fds.erase()` or `i--` logic fails for any reason (e.g. the iterator is invalid), the fd stays in the vector and will be double-closed by the destructor. While unlikely with the current code, it's a design fragility.

Additionally, both `handelNewClient()` and the disconnect handler manipulate `fds`. If an exception is thrown between `close(p_it->fd)` and `fds.erase(p_it)`, the closed fd remains in the vector and will be double-closed by `~Server()`. Calling `close()` on an already-closed fd is UB: it may close a **different** fd that was assigned the same number.

**Recommendation:** Set the fd to -1 before closing, and check for -1 in the destructor:

```cpp
// In disconnect handler:
close(p_it->fd);
p_it->fd = -1;  // prevent double close
this->fds.erase(p_it);

// In destructor:
Server::~Server() {
    for (size_t i = 0; i < fds.size(); i++) {
        if (fds[i].fd >= 0)
            close(fds[i].fd);
    }
}
```

---

### Issue #6 — MINOR: `send()` return values not fully handled

**Files:** `Server/Server.cpp` (`wellcomeMSG`), `Nick.cpp`, `Pass.cpp`, `User.cpp`  
**Severity:** LOW — no crash, but data loss possible

```cpp
// Server.cpp line 358
send(fd, rpl1.c_str(), rpl1.length(), 0);  // return value ignored
```

`send()` may write fewer bytes than requested (partial send). You handle `send() < 0` in some places by throwing, but in `wellcomeMSG()` the return value is completely ignored for all 4 RPL messages. This won't crash but can cause incomplete messages reaching clients.

---

### Issue #7 — MINOR: `main()` missing `return 0`

**File:** `Server/main.cpp`, line 30

```cpp
int main(int ac, char **av)
{
    // ...
    // no return 0; at end
}
```

With `-std=c++98` (your Makefile), falling off the end of `main()` without returning is technically undefined. C++11 made it implicit, but your project targets C++98. Add `return 0;` at the end.

---

### Issue #8 — MINOR: Error code `461` not handled in `handelClient`

**File:** `Server/Server.cpp`, lines 247–260

`User.cpp` line 35 throws `461` (ERR_NEEDMOREPARAMS), but `handelClient()`'s `catch(int err)` block only has explicit handling for `464`, `431`, `432`, `433`, and `462`. Error `461` falls through all the `if` checks silently — no log, no action. The error message was already sent to the client in `User::execute()`, so functionally it's fine, but the server log gives no indication it happened.

---

## OK — No Issues Found

### Issue #9 — No heap memory leaks

You do not use `new` or `delete` anywhere. All objects are:
- Stack-allocated (`Nick nick; User user; Pass pass;` in `handelCommand`)
- Stored in STL containers (`std::map<int, Client>`, `std::vector<struct pollfd>`, `std::string`)

The STL containers manage their own memory. **No heap leaks from manual allocation.**

### Issue #10 — Raw pointers in `nick_names` map (safe but fragile)

**File:** `Server/Server.hpp`, line 42

```cpp
std::map<std::string, Client *> nick_names;
```

These point to `Client` objects inside `std::map<int, Client> clients`. This is safe because `std::map` guarantees pointer/reference/iterator stability — inserting or erasing other elements does not invalidate existing pointers.

You correctly remove the nickname entry **before** erasing the client (lines 328–330):
```cpp
this->removeNickMap(nick);    // remove pointer first
this->clients.erase(it);      // then erase the object
```

**Caution:** If you ever change `clients` to `std::unordered_map`, pointers can be invalidated on rehash → segfault.

---

## Other Code Quality Observations (Not Memory Related)

### A. `Client` class — implicit copy constructor / assignment operator

`Client.hpp` does not declare a copy constructor or `operator=`. All members are `int`, `bool`, and `std::string` — the compiler-generated defaults are correct. `std::map::insert` copies the `Client` object and this works fine. **No issue.**

### B. `Server` class — missing copy constructor / assignment operator

`Server.hpp` does not declare a copy constructor or `operator=`. The class holds `std::vector<struct pollfd>` with raw fd ints and `std::map<std::string, Client*>` with raw pointers. If a `Server` object were ever copied, the fds would be double-closed and the pointers shared. Currently, `Server` is never copied (only one instance exists in `main()`), so this is not a bug, but consider making the class non-copyable:

```cpp
private:
    Server(const Server &);
    Server &operator=(const Server &);
```

### C. `Command` class stores a raw `Server*` pointer

`Command.hpp` line 18: `Server* server;`. This is set by `setServer(this)` in `handelCommand()`. Since `Nick`, `User`, and `Pass` objects are stack-allocated and destroyed at the end of `handelCommand()`, and the `Server` lives for the entire duration, this pointer is always valid. **No dangling pointer issue.**

---

## Quick Fix Checklist

- [x] ~~**Fix #1** — Move `clients.erase(it)` inside the `if` block~~ **(DONE)**
- [x] ~~**Fix #2** — Close all FDs in `~Server()` destructor~~ **(DONE)**
- [ ] **Fix #3** — Wrap `fd_to_NonBlocking()` in try/catch, close `newClient_fd` on failure
- [ ] **Fix #5** — Guard against double-close (set fd to -1 after closing)
- [ ] **Optional #4** — Refactor the `fds` erasure loop for clarity
- [ ] **Optional #6** — Handle `send()` partial writes
- [ ] **Optional #7** — Add `return 0;` at end of `main()`
- [ ] **Optional #8** — Add `461` handling in `handelClient` catch block
