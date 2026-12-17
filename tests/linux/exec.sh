#!/bin/sh
# Runs a program tests/run.sysl built for aarch64 Linux in the Docker container yalibc-aarch64
# (YALIBC_LINUX_CONTAINER names another), as tests/linux/toolchain's `run` names it:
#
#     tests/linux/exec.sh [-m] <program>
#
# stdin, stdout and stderr are the program's; -m puts its stderr on its stdout inside the container,
# so the two keep the order the bytes were written in. The program's environment is the YALIBC_TEST_
# variables of this script's alone, which the runner sets. Its exit status is this script's, and a
# program ended by a signal ends this script by the same signal, so that the runner reports it as it
# reports a program it ran itself (docker exec answers 128 + the signal's number, which an exit
# status can be too). It runs as this script's user and group, so a file's permissions bind it as
# they bind a program the host runs, which root's would not. The container is started where it is not running, and made where there is
# none, with $HOME at its own path inside: the program, and so the runner's build directory (TMPDIR),
# must be beneath it.
container=${YALIBC_LINUX_CONTAINER:-yalibc-aarch64}
merged=0

if [ "$1" = -m ]; then
    merged=1
    shift
fi
program=$1
signal=$program.signal

if [ "$(docker inspect -f '{{.State.Running}}' "$container" 2>/dev/null)" != true ]; then
    docker start "$container" >/dev/null 2>&1 ||
        docker run -d --name "$container" --platform linux/arm64 -v "$HOME:$HOME" debian:stable-slim sleep infinity >/dev/null ||
        exit 125
fi

# Run inside the container by its perl: the environment narrowed to the YALIBC_TEST_ variables, the
# program waited for, killed past a minute (the runner gives up at 30 s, and a docker exec it kills
# leaves its process running), and a signal that ended it written to the file $signal by name.
script='
use Config;
my ($merged, $signal) = splice @ARGV, 0, 2;
%ENV = map { $_ => $ENV{$_} } grep { /^YALIBC_TEST_/ } keys %ENV;
open STDERR, ">&", \*STDOUT if $merged;
my $pid = fork;
exit 126 unless defined $pid;
if (!$pid) { exec { $ARGV[0] } @ARGV; exit 127 }
$SIG{ALRM} = sub { kill "KILL", $pid };
alarm 60;
waitpid $pid, 0;
if ($? & 127) {
    open my $f, ">", $signal;
    print $f ((split " ", $Config{sig_name})[$? & 127]);
    close $f;
    exit 128 + ($? & 127);
}
exit $? >> 8;
'

set --
for name in $(env | sed -n 's/^\(YALIBC_TEST_[A-Za-z0-9_]*\)=.*/\1/p'); do
    set -- "$@" -e "$name"
done
rm -f "$signal"
docker exec -i -u "$(id -u):$(id -g)" "$@" "$container" perl -e "$script" "$merged" "$signal" "$program"
status=$?

if [ -f "$signal" ]; then
    name=$(cat "$signal")
    rm -f "$signal"
    trap - "$name" 2>/dev/null
    kill -s "$name" $$ 2>/dev/null
fi
exit $status
