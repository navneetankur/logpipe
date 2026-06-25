# logpipe - connect the stdin/stderr of one process to another
```sh
logpipe cat -- echo hi
hi
# same as
echo hi | cat
#except shell will not be kept running

mkdir -p ~/.cache/svlogd/sway
logpipe svlogd -ttt ~/.cache/svlogd/sway -- sway

# same as
sway | logpipe svlogd -ttt ~/.cache/svlogd/sway
# except shell wil not be kept running
```

Main use is, prevent one extra pip presest in systed service which is of shell. And to keep the MAINPID belonging to actual process rather than shell.
