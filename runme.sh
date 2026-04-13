#!/bin/bash
make > /dev/null

echo "Старт выполнения" > result.txt

bash create_A_file.sh

echo "Копирование A -> B " >> result.txt
./myprogram A B

echo "gzip A и B" >> result.txt
gzip -c A > A.gz
gzip -c B > B.gz

echo "Распаковка B.gz -> C" >> result.txt
gzip -cd B.gz | ./myprogram C

echo "Копирование A -> D с блоком 100" >> result.txt
./myprogram -b 100 A D

echo "" >> result.txt
echo "Итоги" >> result.txt
for f in A A.gz B B.gz C D; do
    stat "$f" >> result.txt
done

make clean > /dev/null