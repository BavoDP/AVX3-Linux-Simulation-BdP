#! /bin/sh

cat <<EOF | nc -U /tmp/hj/gui_pipe

1 main show 1
1 align mode 0

EOF

while true
do
sleep 1; 
echo "1 incontrol reverse_0  80" | nc -U /tmp/hj/gui_pipe
echo "1 align reverse_0  0" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 incontrol reverse_0  70" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 incontrol reverse_0  60" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 incontrol reverse_0  50" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 incontrol reverse_0  40" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 incontrol reverse_0  30" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 incontrol reverse_1  70" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 incontrol reverse_1  60" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 incontrol reverse_1  50" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 incontrol reverse_1  40" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 incontrol reverse_1  30" | nc -U /tmp/hj/gui_pipe
sleep 5;
done;