#!/bin/sh
echo "Enter a number:"
read n
fact=1
while [ $n -gt 0 ]
do
    fact=`expr $fact \* $n`
    n=`expr $n - 1`
done
echo "Factorial is: $fact"

#!/bin/sh
echo "Enter filename:"
read filename
lines=`wc -l < $filename`
words=`wc -w < $filename`
echo "Number of lines: $lines"
echo "Number of words: $words"

#!/bin/sh
echo "Enter a number:"
read n
i=1
while [ $i -le 10 ]
do
    result=`expr $n \* $i`
    echo "$n x $i = $result"
    i=`expr $i + 1`
done
