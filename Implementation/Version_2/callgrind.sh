source ./scripts.config
bash debug_compile.sh
valgrind --tool=callgrind ./$program < ../Tests/$file.txt > ../Tests/$file.myoutput.txt
kcachegrind
