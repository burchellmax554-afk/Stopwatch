This project implements a fully functional digital stopwatch on the FRDM-MCXN947 microcontroller platform as part of an embedded systems laboratory assignment. The stopwatch supports 
pause, reset, and record (lap) functionality and displays time with two decimal places of precision. User interactions are managed through hardware button inputs, while timing accuracy 
is maintained using MCU hardware timers and periodic interrupt-driven updates.

The software architecture is built on a multitasking environment that uses semaphores to safely share timing and state data between concurrent tasks. This ensures reliable coordination 
between the time-keeping logic, display updates, and user input handling processes. Through careful timer utilization and task synchronization, the system demonstrates robust real-time 
behavior suitable for embedded timing applications.
