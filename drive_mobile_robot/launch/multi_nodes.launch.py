from  launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import ExecuteProcess

def generate_launch_description():

    turtlesim_node1 = Node(
        package = 'turtlesim',
        executable = 'turtlesim_node',
        name = 'turtlesim_node1',
        output = 'screen'
    )

    # using spawn
    spawn_turtle2 = ExecuteProcess(
        cmd = ['ros2', 'service', 'call', '/spawn', 'turtlesim/srv/Spawn',
       '{x: 2.0, y: 2.0, theta: 0.0, name: "turtle2"}'],
        name = 'spawn_turtle2'
    )
    turtlesim_driver1 = Node(
        package = 'drive_mobile_robot',
        executable = 'drive_turtle',
        name = 'turtlesim_driver1',
        output = 'screen'
    )
    turtlesim_driver2 = Node(
        package = 'drive_mobile_robot',
        executable = 'drive_turtle',
        name = 'turtlesim_driver2',
        parameters = [{'cmd_vel_topic': '/turtle2/cmd_vel'}],
        output = 'screen'
    )
    
    
    return LaunchDescription([
        turtlesim_node1,
        spawn_turtle2,
        turtlesim_driver1,
        turtlesim_driver2
    ])