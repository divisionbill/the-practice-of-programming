What are some input sequences that might cause a quicksort implementation to display worst-case behavior?
Try to find some that provoke your library version into running slowly. Automate the process so that you can specify and perform a large number of experiments easily. 

No compiler optimizations:
random       16.294 sec
sorted       3.910 sec
reverse      5.297 sec
equal        4.189 sec
organ_pipe   4.895 sec

With compiler optimizations (O3)
random       9.381 sec
sorted       2.122 sec
reverse      3.089 sec
equal        2.145 sec
organ_pipe   2.899 sec
