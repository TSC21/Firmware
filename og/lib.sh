# Helpers for the runs of the old Windows guides. Every command is run as a user types it.
out=${OG_OUT:-/cygdrive/c/og}; mkdir -p "$out"
run() { # NAME COMMAND: run it, keep the log, print exit code, time and the lines that matter
	local n=$1 t=$SECONDS c; shift
	echo; echo "##### $n: $*"
	timeout -k 30 "${LIMIT:-6000}" bash -c "$*" > "$out/$n.log" 2>&1; c=$?
	echo "RESULT $n exit=$c seconds=$((SECONDS - t)) lines=$(wc -l < "$out/$n.log")"
	if [ $c = 0 ]; then
		tail -n "${TAIL:-6}" "$out/$n.log" | cut -c1-300
	else
		echo "--- first error lines"
		grep -n -i -m 14 -E '(^|[^a-z_-])(error|fatal|cannot|denied|traceback)([^a-z_-]|$)|not found|No module|No such file|No rule' "$out/$n.log" | cut -c1-420
		echo "--- end of the log"
		tail -n "${TAIL:-25}" "$out/$n.log" | cut -c1-420
	fi
	return $c
}
summary() { # NAME: how many files failed, and the kinds of errors, after a build with -k 0
	local f=$out/$1.log
	echo "SUMMARY $1: $(grep -c -E '^FAILED: ' "$f") failed steps, $(grep -c -E '(error|Error): ' "$f") error lines"
	grep -E '^FAILED: ' "$f" | cut -c1-160 | head -40
	echo "--- kinds of errors"
	grep -h -o -E '(fatal error|error|undefined reference|multiple definition)[: ].*' "$f" | sed -E "s/[‘’\`']//g" | cut -c1-150 | sort | uniq -c | sort -rn | head -40
}
again() { # NAME COMMAND: repeat while the only thing missing is a Python module
	local n=$1 i m; shift
	for i in 1 2 3 4 5 6 7 8 9; do
		run "$n-$i" "$*" && return 0
		m=$(grep -o -E "No module named '?[A-Za-z0-9_.]+" "$out/$n-$i.log" | head -1 | sed -E "s/No module named '?//; s/\..*//")
		[ -n "$m" ] || return 1
		case $m in em) m='empy<4';; yaml) m=pyyaml;; genmsg) m=pyros-genmsg;; serial) m=pyserial;; nacl) m=pynacl;; Crypto) m=pycryptodome;; esac
		echo "MISSING MODULE $m"
		run "$n-pip-$i" "pip3 install --user '$m'" || return 1
	done
	return 1
}
