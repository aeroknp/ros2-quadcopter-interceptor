# Fawkes Quadrotor Interceptor

Fawkes is a ROS 2 and Gazebo based software in the loop simulation environment for developing and experimenting with autonomous quadrotor guidance and control.

The project brings together a simulated quadrotor, a ROS 2 state estimation and control pipeline, and a configurable moving target inside Gazebo. It provides an environment for studying autonomous flight behaviour and guidance algorithms.

## Features

1. **Gazebo quadrotor model** with a custom motor system plugin.
2. **ROS 2 integration** through `ros_gz_bridge`.
3. **State estimation node** that converts Gazebo odometry into the project's vehicle state message.
4. **Guidance state machine** with liftoff, hover, pure pursuit and proportional navigation code paths.
5. **Cascaded control pipeline** that converts guidance commands into motor commands.
6. **Moving target publisher** that publishes target state and updates a target visual in Gazebo.
7. **Configurable mission and target initial conditions** through launch arguments.

## System Architecture

Fawkes is organized as a ROS 2 and Gazebo simulation pipeline. Gazebo simulates the quadrotor and publishes its odometry. The state estimation node converts this odometry into the project's `VehicleState` message.

The target publisher maintains the target's position and velocity, publishes the target state to ROS 2, and updates the target visual in Gazebo. The guidance node uses the vehicle and target states to calculate acceleration commands. These commands are passed to the controller, which combines them with the vehicle state to generate motor commands. Finally, the Gazebo motor plugin applies the motor commands to the simulated quadrotor.

## Repository Structure

```text
ros2-quadcopter-interceptor/
├── ros2_ws/
│   └── src/
│       ├── fawkes_bringup/        # Launch files and simulation asset installation
│       ├── fawkes_common/         # Shared math, state and utility code
│       ├── fawkes_control/        # Cascaded controller and motor mixing
│       ├── fawkes_estimation/     # Vehicle state estimation
│       ├── fawkes_guidance/       # Mission state machine and guidance laws
│       ├── fawkes_ground_station/ # Ground station package
│       ├── fawkes_msgs/           # Custom ROS 2 messages
│       ├── fawkes_sim/            # Gazebo motor plugin
│       └── fawkes_target/         # Target state and Gazebo visual publisher
└── simulation/
    ├── models/
    │   └── fawkes/                # Fawkes Gazebo model
    └── worlds/                    # Gazebo worlds
```

The bringup package installs the simulation world and model assets into its package share directory for use by the launch file.

## Requirements

The project is configured for the following environment:

1. Ubuntu 24.04
2. ROS 2 Jazzy
3. Gazebo Sim 8, also known as Gazebo Harmonic
4. `colcon` build tools
5. `ros_gz` integration packages

A compatible C++ compiler and CMake are also required. The project uses ROS 2 `ament_cmake` packages.

The commands below assume ROS 2 Jazzy is installed under `/opt/ros/jazzy`.

## Installation

### 1. Install ROS 2 and Gazebo Integration Dependencies

Install ROS Gazebo integration and build tools:

```bash
sudo apt update
sudo apt install ros-jazzy-ros-gz \
                 python3-colcon-common-extensions \
                 python3-rosdep \
                 build-essential \
                 cmake
```

If `rosdep` has not been initialized on your system, initialize it once:

```bash
sudo rosdep init
rosdep update
```

### 2. Clone the Repository

```bash
git clone https://github.com/aeroknp/ros2-quadcopter-interceptor.git
cd ros2-quadcopter-interceptor
```

### 3. Install Package Dependencies

```bash
source /opt/ros/jazzy/setup.bash
rosdep install --from-paths ros2_ws/src --ignore-src -r -y
```

### 4. Build the Workspace

```bash
cd ros2_ws
colcon build --symlink-install
```

Source the workspace after a successful build:

```bash
source install/setup.bash
```

For a new terminal, source both ROS 2 and the workspace:

```bash
source /opt/ros/jazzy/setup.bash
source <path-to-ros2-quadcopter-interceptor>/ros2_ws/install/setup.bash
```

## Running the Simulation

After building the workspace and sourcing its setup file, launch the SITL environment:

```bash
ros2 launch fawkes_bringup sitl.launch.py
```

The launch file starts Gazebo, the ROS Gazebo bridge, the estimator, target publisher, guidance node and controller node.

### Launch Arguments

The launch file currently declares the following arguments:

| Argument | Default | Description |
|---|---:|---|
| `mission` | `chase` | Mission task: `hover`, `loiter` or `chase` |
| `target_x` | `0.0` | Initial target X position |
| `target_y` | `3.0` | Initial target Y position |
| `target_z` | `2.0` | Initial target Z position |
| `target_vx` | `1.0` | Initial target X velocity |
| `target_vy` | `0.0` | Initial target Y velocity |
| `target_vz` | `0.0` | Initial target Z velocity |

For example, to launch the hover mission with a different target initial position:

```bash
ros2 launch fawkes_bringup sitl.launch.py \
    mission:=hover \
    target_x:=2.0 \
    target_y:=0.0 \
    target_z:=2.0
```

The target publisher also declares a `publish_rate` parameter, whose default is `20.0` Hz. It is not currently exposed as a launch argument.

## ROS 2 Interfaces

The main interfaces used by the system include:

| Interface | Purpose |
|---|---|
| `/fawkes/odometry` | Gazebo odometry input |
| `/vehicle_state` | Estimated vehicle state |
| `/target_state` | Target position and velocity |
| `/guidance_command` | Guidance acceleration command |
| `/fawkes/motor_rpm` | Motor command input to the Gazebo plugin |
| `/imu` | Bridged IMU data |
| `/gps` | Bridged GPS data |

The project also defines custom messages in `fawkes_msgs`, including vehicle state, target state, guidance command and motor command messages.

## Development Notes

1. This project is a simulation and development environment, not a certified flight control system.
2. Guidance and controller performance depend on parameter selection and require systematic testing.
3. Simulation results should be checked against expected physical behaviour and, where appropriate, independent models.
4. The current loiter guidance implementation is a placeholder.
5. The ground station package is a scaffold.

## Contributing

Contributions, bug reports and suggestions are welcome. When reporting an issue, include:

1. Ubuntu, ROS 2 and Gazebo versions.
2. The exact build or launch command.
3. Relevant terminal output.
4. Steps to reproduce the issue.

For changes to guidance or control algorithms, include the assumptions, coordinate frame conventions and test scenario used.

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.
