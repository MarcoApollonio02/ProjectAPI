source ./scripts.config
gcc $program.c -Wall -Werror -O2 -std=gnu11 -lm -g3 -fsanitize=address -o $program 
./$program < ../Tests/$file.txt  > ../Tests/$file.myoutput.txt
diff ../Tests/$file.myoutput.txt ../Tests/$file.output.txt > differences.txt
