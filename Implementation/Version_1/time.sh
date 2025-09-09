source ./scripts.config
gcc -Wall -Werror -O2 -o $program $program.c
/usr/bin/time -v ./$program < ../Tests/$file.txt > ../Tests/$file.myoutput.txt
