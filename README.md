# LineFollower-RL

## Project Overview

This is Turtle, my line follower robot built to explore the use of Reinforcement Learning in robotics.

My goal was to build a relatively fast line follower, improve upon my previous design, and experiment with controlling a physical robot using a trained AI model.

I wanted to see how a Reinforcement Learning controller would compare to a more traditional PID-based approach, especially when transitioning from a simulated environment to a real robot.

![LineFollower-RL](Media/cover.jpeg)

## The Build

I started by researching other line follower robots to see how I could improve my first line follower.

I needed faster and lighter motors, and the best choice for me was the N20 1000 RPM motor. They are cheap, somewhat fast, and also very light.

The main body is made out of PETG since it is both strong and rigid. I made the motor mounts pretty wide, with the distance between the wheels being 12 cm for better control during fast turns. I had to reinforce the motor mounts to try to prevent bending and uneven contact between the wheels and the ground. That is why I added ridges parallel to the direction in which the mounts tended to bend.

![LineFollower-RL](Media/base.jpeg)

The wheels are custom-made out of silicone. I made them long and narrow for good traction. They were made using a 3D-printed mold in which I placed the 3D-printed wheel and poured silicone around it. They turned out quite well, the only downside being that the silicone is a bit harder than I imagined. A softer material might have been better, but it works well enough.

![LineFollower-RL](Media/wheels.jpeg)

The control board is an ESP32 that communicates via a web interface with my phone for configuration and with an Xbox controller for start and stop commands.

The motors are controlled by a TB6612FNG dual H-bridge and are powered by a 2S LiHV battery, with PWM used to limit the average voltage applied to the motors to approximately 6 V.


## The Sensors

I used a collection of three arrays of TCRT5000 IR sensors: five in the front, arranged in a straight line, and two arrays of three sensors on the sides, placed at an angle to detect turns early and handle sharp turns better.

I had to do a lot of filtering in the detection algorithms due to problems I encountered during testing.

I needed a way to make the sensors' distance from the ground easily adjustable so that setup and calibration would be quick.

The way I accomplished that was by using small springs instead of fixed spacers at the mounting points. The springs can be compressed using nuts, allowing me to adjust the distance from the ground by tightening or loosening them.

![LineFollower-RL](Media/build.jpeg)

## The PID Algorithm

I decided to implement a PID controller as a baseline for controlling the robot.

I first made the algorithm by assigning a weight to each sensor. At every sensor reading, the algorithm calculates the "error", which is the weighted average of the sensor readings. This helps determine where the line actually is, rather than just detecting which sensors can see it.

Later, I realized that this approach might not work well in sharp turns.

I came up with another mode, the "Extreme" mode.

The Extreme mode does something quite simple. Since the outer sensors detect sharp turns earlier, they are the first to know when a sharp turn is coming.

This made me realize that if an outer sensor detects a sharp turn, it could override the PID loop and initiate a sharp turn immediately.

I had to tune the duration of this sharp turn based on the maximum motor speed and the time it actually took my robot to navigate the turn.

Another thing I implemented was calculating the current error value based partly on the previous one, with the error being 70% of the current reading and 30% of the previous reading. This was meant to reduce the impact of faulty sensor readings and smooth out transitions during fast turns.

One thing I realized was that maybe 11 sensors were too many and that fewer sensors might yield better results.

That is why I made two PID loops: one that runs using all the sensors and another that runs using the five middle sensors and two outer sensors, the innermost ones on both sides.

PID run video:

![LineFollower-RL](Media/pid.gif)

## RL Control

I had an idea that maybe an AI model trained to control this line follower robot could compete with the PID algorithm and perhaps even perform better.

I started by modeling the rough shape of the robot in Unity, with the wheels and sensors placed in the same orientation as on the real robot.

I tried my best to measure all the main components accurately in Unity so that the virtual robot would be a good representation of the real one.

Afterwards, I started writing the movement code.

I approached it in a simple manner: I applied a vector force to each of the wheels, just like the real robot does, and tried to make the physics simulation match reality as closely as possible in terms of acceleration, deceleration, friction, angular velocity, and linear velocity.

I played with the parameters until the virtual robot felt pretty much the same as the real one, at least empirically.

For the virtual sensors, I used raycasting to detect the line. Each raycast detects where it hits the track plane, and the color of that pixel is extracted. A black pixel means that the line is present, while a white pixel indicates otherwise.

Afterwards, I modeled the state for the ML algorithm.

The first state was a basic one: 11 binary sensor readings and two continuous values representing the amount of power given to the left and right motors.

It started out well, but eventually I stumbled across an issue: the model couldn't learn how to handle sharp turns.

I decided to change the state representation for line detection.
Instead of using all 11 binary sensor readings, I used only nine, along with one memory value.

The leftmost and rightmost sensors were used as flags. They only mattered when the line was no longer visible to the other sensors. If the last sensor to see the line was the right one, the flag would be 1. If the left sensor was the last to see it, the flag would be -1.

Next came modeling the reward system.

At first, the robot would receive a positive reward for staying on the line and would be penalized for not seeing it. The reward would increase the closer the line was to the central sensor.

Later, I discovered that I had to penalize the robot for staying in place because it would find a loophole: if it did nothing, the reward would be 0 instead of negative.

One more thing I added was checkpoints.

If the robot moved forward through a checkpoint, it would receive a positive reward. However, if it collected the same checkpoint twice, it would be heavily penalized and the episode would end.

I also added barriers, with hitting them resulting in the same punishment as collecting a checkpoint for the second time.

I let the simulation run on multiple tracks in parallel so that learning would happen faster and the robot could learn on a variety of different track layouts.

In the end, the simulated robot was able to complete a pretty difficult track three times in a row in the virtual environment.

RL Training video:

![LineFollower-RL](Media/train.gif)

## Transition to Reality

The transition was a bit difficult.

I had to convert the ONNX file into C code in order to run the model on the ESP32.

The initial run looked promising, but I discovered a hard truth: my sensors were jittery and not very consistent.

The robot was trained in a pretty much perfect environment, with nearly perfect sensors and predictable physics.

Reality was quite different. Traction wasn't perfect, the sensors gave awkward readings, and their behavior was not very consistent.

I tried to make the most of what I had, and I got it working by moving the sensors closer to the ground, which reduced some of the false readings.

It was working decently at low speeds, pretty consistently, I'd say.
In the simulation, for the robot to even work properly, I had to reduce its maximum speed quite a lot.
It only ran at about 30% of full power. Otherwise, the simulated robot became unstable and very hard to control, like trying to balance a collapsed umbrella.

That meant that the robot was comfortable at low speeds but unstable at high ones.

Therefore, the real robot was able to complete the track at low speeds since it had enough time to adjust and make the right decisions.

However, whenever I tried to increase the speed, it quickly became unstable and unreliable.

RL run video:

![LineFollower-RL](Media/rl.gif)

## Conclusions

I do believe there is something to learn here: sometimes, simple is better.

The PID algorithm, although not as complex or context-aware, gave better results due to its simplicity and because, in my implementation, inconsistent sensor readings and occasional false detections had less of an impact on the control process.

This project, although not perfect, taught me a lot of things:

- First of all, I started understanding and implementing RL in robotics. I had wanted to start studying AI for a while, and this was exactly the excuse I needed to start getting into RL for robotics.

- Secondly, simple solutions can sometimes be better than complex ones.

- My third conclusion is that I have a lot more to learn, and I am very happy that I had the chance to see just how vast and complex robotics can get. To me, this means there is a lot more to explore and a lot more to learn, and I love learning.

If I had to do it again, I would do it differently. And perhaps that's a good thing, because it means I actually learned something.
