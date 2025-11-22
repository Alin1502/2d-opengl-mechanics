Project created by Magureanu Alin, Bitlan Adrian Gabriel and Branet Cristian Gabriel.

	STORY OF THE GAME

	Your name is Lawson James. Falsely accused of a crime you didn't do, you've been thrown into the country's most notorious prison. A fortress
so impenetrable that escape is considered impossible. You are looking at a twenty years sentence. Twenty years behind the cold, iron bars,
alongside the most dangerous criminals in the world. 
	And there is more to this. The one who betrayed you wasn't a stranger, it was Carl, your closest friend, the man you trusted with everything. He ratted you
out so he could save himself. And now, while he walks free, you are trapped in this living hell.
	You’re not going to sit quietly. Twenty years for a crime you didn’t commit? Not a chance. Using every trick you know,you are planning an escape no one
else even dared to imagine. And when you get out, Carl will pay for what he's done.
	And it won't be easy. Guards patrol like predators, the cells are iron cages and every corner hides danger. You will need to move like a ghost 
through the corridors, grab whatever tools and weapons you can find, avoid the guards, and the most importantly, use the environment to your advantage. 
	The prison thinks it can break you. It’s wrong. Every step, every shadow, every weakness you exploit brings you closer to freedom.. and to revenge.


	Inputs, Collisions and Mechanics explained:
As characters and other objects, we have used multiple geometrical shapes. We have the main character, that can move, jump, shoot a bullet and take damage/restore health. The guard is the static rectangle found in the right side of the screen. Above him is displayed a health bar, formed of 3 red rotating squares, and for each bullet that hits the guard, one health point will drop( 3 hits = guard dies). If the main character collides with the guard, he will take damage( the character turns red (trying to simulate blood) and gets knocked back). If you hit the guard again, you're dead. Fortunately, you can go to the cross found on the left side of the screen, and when you interact with it, you will restore your health. 
	Everything was done in main.cpp, including the drawing of the vertices. Most of the global variables are found in the top of the page, with explanatory names. squarePositions defines the main characther, squarePositions2 defines the guard. The variables centerX, centerY, centercrossX, centercrossY were used to help with the collision. Gravity was implemented by simulating Time.deltaTime ~ basically, the difference between currentTime and lastTime will be a frame, such that we can increase the upwards velocity accordingly. Gravity is negative, velocity is positive, and for every frame, the velocity will decrease untill it becomes 0, then the player will start to fall. For future improvement of the project, gravity can be tweaked( in case the guard moves, so you can avoid him / avoid other obstacles). Same principle used for the player movement, with delta time (you gotta press space for bullet). For the collision detection, we have used fabs ( floating absolute ), as it detect even when the difference might be negative.
	
