#!/bin/bash
# mingw.sh FIRST LAST: px4.exe from MinGW links at every commit from FIRST to LAST, built as the job "cross" of compile_windows.yml builds it
bad=0; for c in $(git rev-list --reverse $1~1..$2); do git checkout -q -f $c || exit 1; echo "== $(git log -1 --format='%h %s')"; b=$(date +%s)
	if make px4_sitl_mingw > /tmp/build.log 2>&1 && [ -f build/px4_sitl_mingw/bin/px4.exe ]; then echo "RESULT px4.exe $(stat -c %s build/px4_sitl_mingw/bin/px4.exe) bytes, $(($(date +%s) - b)) s"; else echo "BAD"; grep -E "error|undefined|FAILED" /tmp/build.log | head; bad=1; fi; rm -f build/px4_sitl_mingw/bin/px4.exe; done
echo "RESULT group: $([ $bad = 0 ] && echo good || echo BAD)"; exit $bad
