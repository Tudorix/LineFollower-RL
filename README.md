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

I needed a way to make the sensor dsitance to the ground easily adjustable for the setup and calibration to be quick. The way i accomplished
that was by, instead of having a fixed distancer to the mounting point I opted for a small spring that can be compressed by a nut, this way I can
adjust the distance to the ground by tightning the nuts that are compressing the sensor springs.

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

One thing I realised was that maybye 11 sensors might be too many and that fewer sensors may yieldbetter results,
that is why I made 2 PID loops, one that runs on all the snesors, and anothe rone that runs on the 5 middle sensors and 2
extreme ones, the most inner ones on both sides.

# RL Control

I had a idea that maybe a AI model trained to control this line follower robot might be able to compete with the PID algorithm
and maybe even perform better than the PID.

I started by modeling the rough shape of the robot in Unity, with the wheels and sensors placed in the same orientation as the real robot.
I tryed my best to measure out all the main components in Unity do that the virtual robot would be a accurate representation of the real one.

Afterwards I started by writing the movement code. I approached it in a simple maner: I applyed a vector force to each one of the wheels, just
like the real robot does, and I made it so the physics simulation would match rality the best it could in regards to the acceleration/deceleration
speeds, forces of friction, angular and linear velocity. I played with the parameters until the virtual robot felt pretty much the same as the
real one, at least empirically.

Afterwards I modeled the state for the ML algorithm. The first state was a basic one: 11 binary sensor readings and 2 continuaus values, the amount of power given to the left an right motors. It started out well but eventually I stumbeled across a issue, the model couldnt learn how to handle sharp turns. I decided to change the state for the line detection: only 9 binary sensor readings, one memory number: the left most anr right most sensors were used as flags: they only mattered when the line isnt seen: if the last sensor who saw it was the right one the falg would be 1, if the left sensor was last the falg would be -1.

Onwards came modeling the reward system. At first the robot would recieve pozitive reward for staying on the line and would be penalised for not seeing it. The reward would increase the closer the line would be to the central sensor. Later I discovered that I had to penalise the robot for staying in place becuase it would find a loophole where if it would do nothing the reward would be 0 as opposed to negative. One more thing I added was checkpoints. If the robot goes forward throgh a checpoint it would revieve a pozitive reward, but if it collects a certain checkpoint twice then it would be heavly penalised and the episode would end. And I also added barriers, hitting them having the same punishment as collecting a checkpoint for the 2nd time.

I let the simulation run on multiple tracks in paralel for the learning to happen faster and for the robot to learn on a variety of different track styles. In the end, the simulated robot was able to complete a pretty difficult track 3 times in a row in the virtual envoirement.

# Tranzition to reality

The tranzition was a bit difficult. I had to convert the ONYX file to a C code in order for it to run the model of the ESP32. The initial run looked promissing, but i discovered a hard truth, my sensors were jittery and not very consistant. The robot was trained in a pretty much perfect envoirment, with pretty much perfect sensors and predictable phisics. Reality was quite different: the traction wasnt perfect, sensors gave ackward readings and it was not very consistant.

I tried to make as much as I could out of what i had, and I got it working by making the sensors stay closer to the ground, this reducing a some false readings. I was working decently at low speeds, pretty consistant i'd say. In the simulation, for the robot to even work, I had to reduce its maximum speed a lot. It only ran at about 30% of full power, otherwise the simulated robot became unstable and very hard to control, like trying to balance a collapsed umbrella. That meant that the robot was comfortable at low speeds, and unstable at high ones. Therefore, the robot was able to complete the track at low speeds, since it had time to adjust and to make right decisions, but when i tried to bump un the speed it got unstable and unreliable fast.

# Conclusions

I do believe there is something to learn here: sometimes simple is better. The PID algorithm, altoigh not as complex and as context aware, gave better results due to its simplicity and due to the fact that laggy sensors and false readings didnt affect the decision process of the algorithm. This project, although not perfect, tought me a lot of things:
- First of all I started understanig and implementing RL into robotics. I wanted to start studying AI for a while and this was exactly the excuse I needed to start getting into RL for robotics
- Secondly, simple solutions may be better than complex ones
- Third conclusion is that I have a lot more to learn, and I am very happy that I had the chance to see how vast and complex robotics could get, this to me means that there is a lot more to explore and a lot more to learn, and I love learning.

If i had to do it again I would do it differently, and perhaps that s a good thing, it means i actually learned something.




detecting the line via a raycast, detecting where the raicast is hitting the track plane and extracting the color of that pixel:
a black pixel meaning line is there, a white pixel indicating otherwise.
