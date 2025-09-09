source ./scripts.config
bash debug_compile.sh
valgrind --tool=massif --stacks=yes --massif-out-file=massif.out.txt ./$program < ../Tests/$file.txt > ../Tests/$file.myoutput.txt
massif-visualizer massif.out.txt
# --pages-as-heap=yes