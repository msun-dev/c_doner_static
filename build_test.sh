rm ./main;
rm ./doner.out;
gcc -g -std=gnu99 -Wpedantic -Wall -Werror \
     -Wno-unused-but-set-variable -Wno-unused-variable \
     ./main.c -o ./main &&
./main -c "# DONE: " ./tests/test_py.py &&
cat ./doner.out &&
echo -e "---\nBuild done!\n---"
