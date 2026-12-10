#! /bin/sh

cat <<EOF | nc -U /tmp/hj/gui_pipe

1 align mode 2
1 input throttle_1 30
1 target throttle_1 30
1 align throttle_1 1

1 input throttle_0 80
1 target throttle_0 30
1 align throttle_0 0

EOF

while true
do
sleep 1; 
echo "1 input throttle_0  80" | nc -U /tmp/hj/gui_pipe
echo "1 align throttle_0  0" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input throttle_0  70" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input throttle_0  60" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input throttle_0  50" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input throttle_0  40" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input throttle_0  30" | nc -U /tmp/hj/gui_pipe
echo "1 align throttle_0  1" | nc -U /tmp/hj/gui_pipe
sleep 5;
sleep 1; echo "1 input throttle_0  0" | nc -U /tmp/hj/gui_pipe
echo "1 align throttle_0  2" | nc -U /tmp/hj/gui_pipe
sleep 5;
done;