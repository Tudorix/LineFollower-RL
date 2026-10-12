# LineFollower-RL

# Project Overview

This is Turtle, my line follower robot made for the 2026 RoboChallange Competition. I had in mind
a line follower that is somewhat fast, at least faster than my previous one, and that also has the 
option to be controlled by a trained AI model.

# The Build

I strated by researching other line follower robots to see how I could improve my first line follower.
I needed faster and lighter motors and the best choice for me were the N20 1000rpm motors. They are cheap,
somewhat fast and also very light.

The main body is made out of PETG since it is both strong and rigid. I made the motor mounts pretty wide, the distance
between the wheels being 12cm for better control in fast turns. I had to reinforce the motor motor mounts to try and prevent
bending and uneven contact of the wheels, that is why i added ridges paralel to the bending tendency.

The wheels are custom made out of silicone. I made them long and narrow for good traction. They were made with a 3D printed
mold in which I placed the 3D printed wheel and I poured the silicone around. They trned out quite good, the only downside being
that the silicone is a but tougher than I imagined, a softer material might have been better, but it works well enough.

The control board is a ESP-32 that comnuicates via a Web interface with my phone for configuration and with a Xbox controller
for the start and stop commands.

The motors are controlled my a TB1266FNG double bridge and are powered by a LiHV 2S 8.4v Battery that is being restricted to 6v
by the PWM.

# The Sensors

I used a collection of 3 arrays of TCRT5000 IR sensors, 5 in the fron on a straigth line and 2 arrays or 3 sensors on the sides,
at a angle, to detect turns fast and be able to handle sharp turns better. I had to do a lot of filtering regarding the algotihms
used for detection due to problems I encountered during testing of the robot. 

# The PID Algorithm

Given that this style of competition is based on feedback I decided to go with a PID loop for the control of the robot.

I first made the algorithm by assigning to each sensor a weigth and at every sensor reading the algo calculates the 'error',
it being the weigthed average of the sensor readings, this helping with determiniing where the line actually is, rather than
just detecting which sensors are seeing it.

Later i realisted that in case of sharp turns this might not work. I came up with another mode, the "extreme" mode. The Extreme
mode is doing a simple thing. Given that the outer sensors will detect sharp turns earlyer they are the first to know when a sharp turn
is coming. This logic made me realise that if a outer sensor detects a sharp turn it ca override the PID loop and initiate a sharp turn
instantly. I had to tune the duration of the sharp turn based on max motor speed and the time it actually took my robot to go around a
turn.

Another thing I made was to calculate the current error value also based on the last value, the error being 70%  current read and 30%  
last read in order to try and avoid faulty sensor reads and also smoothen transitions in fast turns.
