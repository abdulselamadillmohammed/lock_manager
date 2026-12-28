# lock_manager


Lock managers are an optimization that increase the performance of concurrent operations.
Use cases: 
1. Avoid attaching a mutex on every object (or table) needed to be managed
2. Avoidance of deadlocks (if Task (process or thread) requires a lock on more than 1 object, multiple tasks can begin to compete and create cycles)


STATUS: basic lock manager implemented 
WORKING ON: fast path locking mechanism 
    - Issue is that for every lock aquisition, you need to obtain an exclusive lock on the mutex of the lock manager which increases waits as number of transactions increases. 

This project is a mini lock manager.

--- 
![Lock Manager](assets/lock-manager.png)
4 bit clock diagram implemented with JK flip flops in master-slave configureation to illustrate OS time quantum based blocks and forced context switching with scheduler (Deprecated)
