rm ./main;
rm ./doner_test.out;
gcc -g -std=gnu99 -Wpedantic -Wall -Werror \
     -Wno-unused-but-set-variable -Wno-unused-variable \
     ./main.c -o ./main
if [ $? -ne 0 ]; then
  echo -e "\n---Test build failed!---\n";
  rm ./main;
  exit 1;
fi
./main -c "# DONE: " -o "doner_test.out" ./tests/test_py.py;
echo "$(<./doner_test.out)";
echo -e "\n---Test done!---\n"
