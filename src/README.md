Component based game project

Description:
    This is a very bare bones project just meant to get the basic functionality going. The game uses SDL2 and YAMl to create a player, enemy, and a crate using different components inctead of separate classes for the objects. Box2D is used to add physics. 

Features:
    - Component based structure
    - The game can render sprites for the player, enemy, and the crate. The sprites were all drawn by me.
    - Space background drawn by me.
    - The game can track position and manage player rotation.
    - WASD controls player movement
    - YAML based level and object creation
    - Behavior components are reusable
    - The player can shoot projectiles in any direction they face
    - The camera follows the player
    - Frame limiting starting in Engine::update
    - JSON Asset manager
    - Player cannot move through objects
    - Enemy has static collision
    - Crate has dynamic collision and can move

Components:
    - Component
        - Handles the abstract base class for all the other components
    - SpriteComponent
        - Handles the sprites for the game, which are currently blocks
    - BodyComponent
        - Handles the objects positions and speed
    - ControllerComponent
        - Handles the key inputs and the movement they correspond to
    - AttackBehaviorComponent
        - Part of BehaviorComponent. It handles how the player attacks and shoots projectiles
    - PatrolBehaviorComponent
        - Also part of BehaviorComponent. Handles how the enemy patrols
    
Controls:
    - WASD
        - Basic directional movement
    - Space
        - Shoot projectile in direction player faces
    - Q 
        - Perform AABB query
    - Mouse
        - Aim raycast

Physics:
    - Raycasting
        - A ray gets projected from the plaer to the mouse
    - AABB Query
        - Pressing Q highlights physics objects
    
Screenshots:

Game Being Loaded
![Game Being Loaded](ProjectLoaded.png)

Player Movement
![Player Movement 1](playerMovement1.png)
![Player Movement 2](playerMovement2.png)

Shooting Projectiles
![Shooting Projectiles](shootProjectiles.png)


Project 3 running with sprites:

![Project 3 running](proj3_running1.png)
![Project 3 running 2](proj3_running2.png)
![Project 3 running 3](proj3_running3.png)
![Project 3 running 4](proj3_running4.png)
![Project 3 running 5](proj3_running5.png)

