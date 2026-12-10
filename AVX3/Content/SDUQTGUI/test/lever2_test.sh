#! /bin/sh

cat <<EOF | nc -U /tmp/hj/gui_pipe

1 align mode 2
1 input reverse_1 30
1 target reverse_1 30
1 align reverse_1 1

1 input reverse_0 80
1 target reverse_0 50
1 align reverse_0 0

EOF

while true
do
sleep 1; 
echo "1 input reverse_0  80" | nc -U /tmp/hj/gui_pipe
echo "1 align reverse_0  0" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input reverse_0  70" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input reverse_0  60" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input reverse_0  50" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input reverse_0  40" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input reverse_0  30" | nc -U /tmp/hj/gui_pipe
echo "1 align reverse_0  1" | nc -U /tmp/hj/gui_pipe
sleep 5;
done;