#! /bin/sh

cat <<EOF | nc -U /tmp/hj/gui_pipe

1 align mode 2
1 input throttle_1 30
1 target throttle_1 30
1 align throttle_1 1

1 input steering 80
1 target steering 30
1 align steering 0

EOF

while true
do
sleep 1; 
echo "1 input steering  80" | nc -U /tmp/hj/gui_pipe
echo "1 align steering  0" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input steering  100" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input steering  90" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input steering  80" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input steering  70" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input steering  60" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input steering  50" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input steering  40" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input steering  30" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input steering  20" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input steering  10" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 align steering  1" | nc -U /tmp/hj/gui_pipe
echo "1 input steering  0" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input steering  -90" | nc -U /tmp/hj/gui_pipe
echo "1 align steering  0" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 input steering  -100" | nc -U /tmp/hj/gui_pipe
sleep 5;
done;