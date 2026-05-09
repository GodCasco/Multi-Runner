# Multi-Runner

A command orchestration system built in C for Linux, where multiple **runner** processes submit commands to a central **controller** that schedules and manages their execution.

---

## Architecture

```
runner -e 1 "sleep 2"  ──┐
runner -e 2 "ls src"   ──┤──► FIFO geral ──► controller
runner -c              ──┘                       │
                                                 │ FIFO privado
                                            runner ◄──┘
```

**runner** — handles user requests. Submits a command to the controller, waits for authorization, executes it, and notifies the controller when done.

**controller** — receives requests from multiple runners, schedules them according to the configured policy, and manages concurrent execution up to a defined limit.

Communication between the two programs is done exclusively via **named pipes (FIFOs)**:
- A single **general FIFO** (`tmp/fifogeral`) for runners to send requests to the controller
- A **private FIFO** per runner (`tmp/fifo_<pid>`) for the controller to send responses back

---

## Usage

### Start the controller
```bash
./bin/controller <parallel-commands> <sched-policy>
```
- `parallel-commands` — maximum number of commands running simultaneously
- `sched-policy` — scheduling policy: `RR` (Round Robin) or `FCFS` (First Come First Served)

### Execute a command
```bash
./bin/runner -e <user-id> "<command>"
```

### Check running and scheduled commands
```bash
./bin/runner -c
```

### Shutdown the controller
```bash
./bin/runner -s
```
The controller will wait for all running commands to finish before shutting down.

---

## Supported Operators

| Operator | Description |
|----------|-------------|
| `\|` | Pipeline between commands |
| `>` | Redirect stdout to file |
| `<` | Redirect stdin from file |
| `2>` | Redirect stderr to file |

**Example:**
```bash
./bin/runner -e 1 "grep root /etc/passwd | wc -l > tmp/out.txt"
```

---

## Scheduling Policies

**Round Robin (RR)** — maintains a separate queue per user and alternates between them, ensuring fairness regardless of how many commands each user has submitted.

**First Come First Served (FCFS)** — single queue ordered by arrival time. Simpler but less fair — a user with many commands can delay others significantly.

---

## Build

```bash
make          # build controller and runner
make clean    # remove binaries and temporary files
```

### Run tests
```bash
make teste_justica_rr    # fairness test with Round Robin
make teste_justica_fcfs  # fairness test with FCFS
make teste_mistos        # test with mixed real commands
```

---

## Logs

Every executed command is logged to `tmp/log.txt`:
```
idUser: 1 | commandId: 12345 | duracao: 1001 ms
idUser: 2 | commandId: 12346 | duracao: 4002 ms
```
