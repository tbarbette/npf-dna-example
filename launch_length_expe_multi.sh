#!/bin/bash

export PATH=$PATH:../build/wrk2-tbarbette/

mkdir -p results

echo "Mode,Length,Throughput" > results/multi.csv
for MODE in {"php","module"}
do
  if [[ $MODE == "php" ]]; then
    echo "Launching PHP server..."
    ./launch_php.sh &
  else
    echo "Launching Nginx module server..."
    ./launch_module.sh &
  fi
  sleep 2

  if [[ $MODE == "php" ]]; then
    FILE_PATH=dna.php
  else
    FILE_PATH=dna
  fi
  for run in $(seq 1 3)
  do
    for i in {128,512,1024,4096,8192,16384,32768}
    do
      wrk -R -1 -d 2 http://localhost:8188/${FILE_PATH}?l=$i | tee logs/dna_$MODE_$i.log
      cat logs/dna_$MODE_$i.log | grep "Transfer/sec" | awk '{printf "'$MODE','$i',%s\n", $2}' >> results/multi.csv
    done
  done
done