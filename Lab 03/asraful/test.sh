#!/usr/bin/bash

num=11

if (( $num == 10))
then
    echo "This is 10"
else
   echo "This is not 10"
fi



arr=(10 11 12 13 14)

for i in {0..4}
do
    echo ${arr[i]}
done
