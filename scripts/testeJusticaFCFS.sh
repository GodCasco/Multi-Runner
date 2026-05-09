POLICY=${1:-FCFS}
PARALLEL=${2:-1}

echo "Teste de justiça | Política: $POLICY | Paralelismo: $PARALLEL"

rm -f tmp/log.txt
./bin/controller $PARALLEL $POLICY &
sleep 0.5

./bin/runner -e 1 "sleep 1" &
./bin/runner -e 1 "sleep 1" &
./bin/runner -e 1 "sleep 1" &
./bin/runner -e 1 "sleep 1" &
./bin/runner -e 1 "sleep 1" &
./bin/runner -e 1 "sleep 1" &
./bin/runner -e 1 "sleep 1" &
./bin/runner -e 1 "sleep 1" &

./bin/runner -e 2 "sleep 4" &
./bin/runner -e 2 "sleep 4" &
./bin/runner -e 2 "sleep 4" &

./bin/runner -e 3 "sleep 2" &
./bin/runner -e 3 "sleep 2" &
./bin/runner -e 3 "sleep 2" &

./bin/runner -e 4 "sleep 5" &
./bin/runner -e 4 "sleep 5" &

./bin/runner -e 5 "sleep 1" &
./bin/runner -e 5 "sleep 1" &
./bin/runner -e 5 "sleep 1" &
./bin/runner -e 5 "sleep 1" &

./bin/runner -s