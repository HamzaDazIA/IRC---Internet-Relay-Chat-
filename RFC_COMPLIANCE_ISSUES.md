q# RFC 1459 Compliance Issues

## Summary
Analysis of IRC server implementation against RFC 1459 specification for PASS, NICK, and USER commands.

**Date**: 2026-02-13

---

## Issue #1: NICK Command - Wrong Error Code (Nick.cpp:108)

**Location**: `Server/Commands/NICK/Nick.cpp:106-113`

**Current Behavior**:
```cpp
else  // Not authenticated
{
    std::string nick_name = Help::nick_name(it_client->second.getNickname());
    std::string err = ERR_PASSWDMISMATCH(nick_name);  // ❌ WRONG ERROR CODE
    if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
    {
        throw std::runtime_error("Error sending ERR_PASSWDMISMATCH to client.");
    }
    throw 464;
}
```

**Problem**:
- Currently sends `ERR_PASSWDMISMATCH` (464) when client tries NICK without authentication
- RFC 1459 Section 4.1.2 lists valid NICK error codes: 431, 432, 433, 436
- **Error 464 is NOT listed as a valid NICK error in RFC 1459**
- Error 464 is meant for "password incorrect" during PASS command, not for NICK

**RFC 1459 Compliance Issue**:
- RFC 1459 does NOT require authentication before NICK command
- NICK can be sent before PASS (though PASS is recommended first)
- No authentication check is mentioned in RFC 1459 for NICK command

**Suggested Fix**:
- Use `ERR_NOTREGISTERED` (451) instead of 464
- Or remove authentication requirement to be fully RFC 1459 compliant
- Error 451 message: "You have not registered"

---

## Issue #2: USER Command - Wrong Error Code (User.cpp:60)

**Location**: `Server/Commands/USER/User.cpp:57-66`

**Current Behavior**:
```cpp
else  // Not authenticated
{
    std::string nick = Help::nick_name(it_client->second.getNickname());
    std::string err = ERR_PASSWDMISMATCH(nick);  // ❌ WRONG ERROR CODE
    if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
    {
        throw std::runtime_error("Error sending ERR_PASSWDMISMATCH to client.");
    }
    throw 464;
}
```

**Problem**:
- Currently sends `ERR_PASSWDMISMATCH` (464) when client tries USER without authentication
- RFC 1459 Section 4.1.3 lists valid USER error codes: 461, 462
- **Error 464 is NOT listed as a valid USER error in RFC 1459**
- Error 464 is meant for password verification failure, not registration state

**RFC 1459 Compliance Issue**:
- RFC 1459 does NOT require authentication before USER command
- USER can be sent before PASS (though PASS is recommended first)
- No authentication check is mentioned in RFC 1459 for USER command

**Suggested Fix**:
- Use `ERR_NOTREGISTERED` (451) instead of 464
- Or remove authentication requirement to be fully RFC 1459 compliant
- Error 451 message: "You have not registered"

---

## RFC 1459 Error Code Reference

### Valid Error Codes by Command (per RFC 1459):

**PASS Command Errors (Section 4.1.1)**:
- 461 ERR_NEEDMOREPARAMS - Missing password parameter
- 462 ERR_ALREADYREGISTRED - Cannot change after registration
- 464 ERR_PASSWDMISMATCH - Wrong password ✅ ONLY VALID FOR PASS

**NICK Command Errors (Section 4.1.2)**:
- 431 ERR_NONICKNAMEGIVEN - No nickname parameter
- 432 ERR_ERRONEUSNICKNAME - Invalid characters in nickname
- 433 ERR_NICKNAMEINUSE - Nickname already taken
- 436 ERR_NICKCOLLISION - Nickname collision detected
- ❌ 464 NOT LISTED as valid error for NICK

**USER Command Errors (Section 4.1.3)**:
- 461 ERR_NEEDMOREPARAMS - Insufficient parameters
- 462 ERR_ALREADYREGISTRED - Already registered
- ❌ 464 NOT LISTED as valid error for USER

**General Registration Error**:
- 451 ERR_NOTREGISTERED - "You have not registered" - for commands requiring registration/authentication

---

## Implementation Status

| Command | RFC Compliant? | Issue | Location |
|---------|----------------|-------|----------|
| PASS    | ✅ Yes         | None  | Pass.cpp - Correctly implemented |
| NICK    | ❌ No          | Wrong error code (464 instead of 451) | Nick.cpp:108 |
| USER    | ❌ No          | Wrong error code (464 instead of 451) | User.cpp:60 |

---

## Recommended Error Code Fix

### Option 1: Use ERR_NOTREGISTERED (451) - Recommended
Add to `Server/Server.hpp`:
```cpp
// 451 ERR_NOTREGISTERED - Returned when client must authenticate/register before command is allowed
#define ERR_NOTREGISTERED(nick) (":ft_irc.1337 451 " + nick + " :You have not registered." + ENDL)
```

Then replace in NICK.cpp and USER.cpp:
```cpp
// OLD (WRONG):
std::string err = ERR_PASSWDMISMATCH(nick_name);
throw 464;

// NEW (CORRECT):
std::string err = ERR_NOTREGISTERED(nick_name);
throw 451;
```

### Option 2: Remove Authentication Requirement (Full RFC 1459)
To be fully RFC 1459 compliant, remove the authentication checks from NICK and USER commands entirely. However, this reduces security.

---

## Notes on Server Security vs RFC Compliance

**Current Implementation**: Requires PASS before NICK/USER (stricter than RFC)

**RFC 1459 Specification**: Recommends but does NOT require PASS first

**RFC 1459 Quote (Section 4.1)**:
> "The recommended order for a client to register is as follows:
> 1. Pass message
> 2. Nick message
> 3. User message"

**Verdict**:
- Enforcing PASS-first is acceptable security practice
- Many modern IRC servers (UnrealIRCd, InspIRCd) do this
- **However, the error codes MUST be correct according to RFC 1459**
- Use error 451 (ERR_NOTREGISTERED), not 464 (ERR_PASSWDMISMATCH)

---

## Impact Analysis

**Current Behavior**:
- Clients receive "Password incorrect" when they haven't authenticated
- This is confusing because:
  - They might not know PASS is required first
  - The message implies wrong password, not missing authentication
  - This is not the error code defined by RFC 1459 for this situation

**After Fix**:
- Clients receive "You have not registered"
- More accurate message
- Compliant with RFC 1459 error code usage
- Better client experience

---

## References
- RFC 1459: https://www.rfc-editor.org/rfc/rfc1459.txt
  - Section 4.1.1: PASS Command
  - Section 4.1.2: NICK Command
  - Section 4.1.3: USER Command
  - Section 6: Error Replies
- Modern IRC Documentation: https://modern.ircdocs.horse/
