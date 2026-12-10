#! /bin/sh

echo  "1 backup_port text \"Port\\n\\nPort engine in back up for a long time" | nc -U /tmp/hj/gui_pipe
echo  "1 backup_starboard text \"Starboard\\n\\nStarboard gearbox is smelly" | nc -U /tmp/hj/gui_pipe

while true
do

sleep 2; echo "1 main show 0" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 main show 1" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 main show 2" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 main_menu tab  0" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 main show 3" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 main_menu tab  1" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 main_menu tab  0" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 main show 4" | nc -U /tmp/hj/gui_pipe
sleep 2

cat <<EOF | nc -U /tmp/hj/gui_pipe

1 active_alarms title_text "Active alarms now"
1 active_alarms text_0  "Alarm 0"
1 active_alarms text_1  "Alarm 1"
1 active_alarms text_2  "Alarm 2"
1 active_alarms text_3  "Alarm 3"
1 active_alarms text_4  "Alarm 4"
1 active_alarms text_5  "Alarm 5"
1 active_alarms text_6  "Alarm 6"
1 active_alarms text_7  "Alarm 7"
1 active_alarms text_8  "Alarm 8"
1 active_alarms text_9  "Alarm 9"
1 active_alarms text_10  "Alarm 10"
1 active_alarms cursor 0
1 active_alarms n_items 11
1 main show 6

EOF

sleep 2; echo "1 active_alarms cursor 0" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 active_alarms cursor 1" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 active_alarms cursor 2" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 active_alarms cursor 3" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 active_alarms cursor 4" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 active_alarms cursor 5" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 active_alarms cursor 6" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 active_alarms cursor 7" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 active_alarms cursor 8" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 active_alarms cursor 9" | nc -U /tmp/hj/gui_pipe
sleep 1; echo "1 active_alarms cursor 10" | nc -U /tmp/hj/gui_pipe
sleep 2; 

cat <<EOF | nc -U /tmp/hj/gui_pipe

1 alarm_details title_text "Alarm 10"
1 alarm_details text_0 "First line of text"
1 alarm_details text_1 "Second line of text"
1 alarm_details text_2 "Third line of text"
1 alarm_details text_3 "Fourth line of text"
1 alarm_details text_4 "Fifth line of text"
1 alarm_details n_items 5
1 alarm_details cursor -1
1 main show 7

EOF
sleep 5;

sleep 2; echo "1 main show 3" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 main_menu tab  0" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 main_menu tab  1" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 main show 5" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 main show 8" | nc -U /tmp/hj/gui_pipe
sleep 2; echo "1 main show 9" | nc -U /tmp/hj/gui_pipe
sleep 5;
sleep 2; echo "1 main show 10" | nc -U /tmp/hj/gui_pipe
sleep 5;


done

