#!/bin/bash

export PATH=$PATH:../build/wrk2-tbarbette/

mkdir -p results

echo "Launching server..."
./launch_module.sh &

sleep 2

echo "Length,Throughput" > results/module.csv
for i in {128,1024,8192}
do
  wrk -R -1 -d 2 http://localhost:8188/dna?l=$i | tee logs/dna_module_$i.log
  cat logs/dna_module_$i.log | grep "Transfer/sec" | awk '{printf "'$i',%s\n", $2}' >> results/module.csv
done