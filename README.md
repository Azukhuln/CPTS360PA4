run/compile/expected output:

$ make
$ sudo insmod main.ko
$ cat /proc/sysprog_counter
  Counter value: 0

$ echo 42 | sudo tee /proc/sysprog_counter
$ cat /proc/sysprog_counter
  Counter value: 42

$ sudo rmmod main
