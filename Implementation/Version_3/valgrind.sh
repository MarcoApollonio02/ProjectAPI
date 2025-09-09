source ./scripts.config
bash debug_compile.sh
valgrind --leak-check=full --track-origins=yes --show-leak-kinds=all -s ./$program < ../Tests/$file.txt > ../Tests/$file.myoutput.txt