make
./DEmoserver 6667 pass &
SERVER_PID=$!
sleep 1
printf "PASS pass\r\nNICK User2\r\nUSER u2 u2 u2 :u2\r\n" | nc localhost 6667 > user2_out.txt &
NC1_PID=$!
sleep 1
printf "PASS pass\r\nNICK User1\r\nUSER u1 u1 u1 :u1\r\nPRIVMSG User2 :Hello from User1\r\n" | nc localhost 6667 > user1_out.txt &
NC2_PID=$!
sleep 1
kill $SERVER_PID $NC1_PID $NC2_PID 2>/dev/null
cat user2_out.txt
