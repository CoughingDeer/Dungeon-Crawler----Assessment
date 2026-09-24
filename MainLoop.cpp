#include "CreatureConstruction.cpp"

/*
* ASSESSMENT ONE - DUNGEON CRAWLER
* Updated 9/23/26
* Updated Push: 9/23/26
* 
* OBJECTIVE LIST:
* COMPLETED - String Utilites 
* Creature Class - COMPLETED
* Limb Class - COMPLETED
* 
* Game Introduction - COMPLETED
* Creature Base Creation - COMPLETED
* Creature Limb Base Creation 
* 
* Implement the creation of individual creatures (both the Player & Enemies)\
* Implement Limbs pointing to the assigned creature
* Implement Game Loop
*	-Player Explores Environment
*	-Player encounters enemy
*	-Player attacks limbs using limbs
*	-Player succeeds, loop continues
* 
* NOTE: The player has a total of a 3x3 grid of limbs
* Each limb has it's own name, health, and damage
* The more limbs you have the more turns you have to attack an enemies limbs
* 
* If a creature loses all it's limbs, it's base health is effected until it dies
* 
* When the player kills a creature, it can gain a new limb.
* The player can chop off a limb as long as it has a head
*/

Creature Player;
Limb PlayerLimbs[3][3];

void GameIntroduction();
int main() {

	GameIntroduction();
	return 0;
}

void GameIntroduction() {

	srand(time(0));

	//The Basic Game Introduction
	std::cout << "Wasting Away" << std::endl;
	std::cout << "A Game Developed by Kaelen Oran" << std::endl; String::spaceBetween();

	std::cout << "You awake as a small creature; clawing and tearing your way out of putrid filth." << std::endl;
	std::cout << "The world around you is harsh and toxic, with puddles of waste and ash surrounding you." << std::endl;
	std::cout << "Even through the horrors ahead - you must evolve to become stronger. Survive the wastes and wear the limbs of your enemies." << std::endl; String::spaceBetween();
	
	//Creates the base Player Creature 
	std::string playerStorage = Creature::randomizeCreatureBase();

	Player.createCreature(Creature::askForPlayerName(), playerStorage, Creature::determineWeakness(15, playerStorage), Creature::determineWeakness(10, playerStorage)); String::spaceBetween();

	std::cout << "You crawl out of your pond as nothing more than a measly " << Player.returnType() << " named " << Player.returnName() << "." << std::endl;
	std::cout << "Your base body has " << Player.returnHealth() << " health points." << std::endl;
	std::cout << "Your base body has " << Player.returnDamage() << " damage points." << std::endl; String::spaceBetween();

	int limbCounter = 0;
	std::string creatureAppend;

	for (int rows = 0; rows < 3; rows++) {
		for (int columns = 0; columns < 3; columns++) {
			bool randomDetermine = rand() % 2;

			if (randomDetermine == true) {

				std::string saveSegment = creatureLimbSegment[rand() % 7];

				creatureAppend = String::Append(Player.returnType(), saveSegment);

				//CURRENT BUG - Damage Points are always equal to health points
				PlayerLimbs[rows][columns].createLimbs(creatureAppend, Creature::determineWeakness(10, saveSegment), Creature::determineWeakness(5, saveSegment));
				std::cout << "You were birthed with a " << PlayerLimbs[rows][columns].returnName() << std::endl;
				std::cout << "This appendage has " << PlayerLimbs[rows][columns].returnHealth() << " health points." << std::endl;
				std::cout << "This appendage has " << PlayerLimbs[rows][columns].returnDamage() << " damage points." << std::endl; String::spaceBetween();
			}
			else if (randomDetermine == false) {
				continue;
			}
		}
	};
}