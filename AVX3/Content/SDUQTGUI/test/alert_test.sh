#! /bin/sh

cat <<EOF | nc -U /tmp/hj/gui_pipe

1 alert show 1
1 alert icon_0 1
1 alert icon_1 2
1 alert icon_0_text "Icon 0 text"
1 alert icon_1_text "Icon 1 text"
1 alert title_text_0 "Title text 0"
1 alert title_text_1 "Title text 1"

EOF

while true
do
sleep 2; echo "1 alert layout 0" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 alert layout 1" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 alert layout 2" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 alert layout 3" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 alert layout 4" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 alert layout 5" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 alert icon_0 1" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 alert icon_0 2" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 alert icon_0 3" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 alert icon_0 4" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 alert icon_0 5" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 alert icon_0 6" | nc -U /tmp/hj/gui_pipe
done;