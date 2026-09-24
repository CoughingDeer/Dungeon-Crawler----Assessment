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

std::string acceptUserInput;

void GameIntroduction();
void createPlayerCreature();
void GameLoop();
void validCommand();
void ExploreForward();
void Battle();

int main() {

	GameIntroduction();
	return 0;
}

void GameIntroduction() {

	std::string Accept = "y";
	std::string Refuse = "n";

	//The Basic Game Introduction
	std::cout << "Wasting Away" << std::endl;
	std::cout << "A Game Developed by Kaelen Oran" << std::endl; String::spaceBetween();

	std::cout << "You awake as a small creature; clawing and tearing your way out of putrid filth." << std::endl;
	std::cout << "The world around you is harsh and toxic, with puddles of waste and ash surrounding you." << std::endl;
	std::cout << "Even through the horrors ahead - you must evolve to become stronger. Survive the wastes and wear the limbs of your enemies." << std::endl; String::spaceBetween();

	createPlayerCreature();

	std::cout << "Would you like to continue? [y/n]" << std::endl;

	std::cin >> acceptUserInput; String::spaceBetween();

	if (String::equalTo(String::toLower(acceptUserInput), Accept)) {
		std::cout << "May the wastes ahead have mercy upon you." << std::endl; String::spaceBetween();
		GameLoop();
	}
	else if (String::equalTo(String::toLower(acceptUserInput), Refuse)) {
		std::cout << "Exiting Game...";
		exit(0);
	}

}

void createPlayerCreature() {
	srand(time(0));

	int limbCount = 0;

	std::string playerStorage = Creature::randomizeCreatureBase();
	std::string creatureAppend;

	Player.createCreature(Creature::askForPlayerName(), playerStorage, Creature::determineWeakness(15, playerStorage), Creature::determineWeakness(10, playerStorage)); String::spaceBetween();

	std::cout << "You crawl out of your pond as nothing more than a measly " << Player.returnType() << " named " << Player.returnName() << "." << std::endl;
	std::cout << "Your base body has " << Player.returnHealth() << " health points." << std::endl;
	std::cout << "Your base body has " << Player.returnDamage() << " damage points." << std::endl; String::spaceBetween();

	for (int rows = 0; rows < 3; rows++) {
		for (int columns = 0; columns < 3; columns++) {
			bool randomDetermine = rand() % 2;

			if (randomDetermine == true) {

				std::string saveSegment = creatureLimbSegment[rand() % 7];

				creatureAppend = String::Append(Player.returnType(), saveSegment);

				//CURRENT BUG - Damage Points are always equal to health points
				PlayerLimbs[rows][columns].createLimbs(creatureAppend, Creature::determineWeakness(10, saveSegment), Creature::determineWeakness(5, saveSegment));
				limbCount++;
			}
			else if (randomDetermine == false) {
				continue;
			}
		}
	};

	std::cout << "The total amount of appedages you were born with was " << limbCount << "." << std::endl; String::spaceBetween();
}

void GameLoop() {
	int winCondition = 7;
	int creatureKillCount = 0;

	std::cout << "You crawl out from your shelter to face the world ahead." << std::endl;
	std::cout << "It's terrifying - but someone little like you must evolve." << std::endl;
	std::cout << "Evolve by collecting the limbs of SEVEN other creatures." << std::endl;

	while (creatureKillCount != winCondition) {
		std::cout << "What will you do now, " << Player.returnName() << "?" << std::endl; String::spaceBetween();

		std::cout << "Explore [e]" << std::endl;
		std::cout << "Rest [r]" << std::endl;
		std::cout << "Check Body [c]" << std::endl;

		std::cin >> acceptUserInput; String::spaceBetween();

		if (String::equalTo(String::toLower(acceptUserInput), "e")) {
			ExploreForward();
		}
		else if (String::equalTo(String::toLower(acceptUserInput), "r")) {
			std::cout << "Rest";
		}
		else if (String::equalTo(String::toLower(acceptUserInput), "c")) {
			std::cout << "Check Body";
		}
	}
}

void ExploreForward() {
	srand(time(0));

	std::cout << "You explore forward..." << std::endl; String::spaceBetween();

	int encounterChance = rand() % 2;

	if (encounterChance) {
		std::cout << "You encountered another creature!" << std::endl; String::spaceBetween();
		Battle();
	}
	else if (!encounterChance) {
		std::cout << "You found nothing." << std::endl; String::spaceBetween();
	}
}

void Battle() {
	std::string creatureBase = Creature::randomizeCreatureBase();
	int baseHealth = 15;
	int baseDamage = 10;

	Creature* newEnemy = new Creature;
	Limb* newEnemyLimbs = new Limb;

	newEnemy->createCreature("ENEMY", creatureBase, Creature::determineWeakness(baseHealth, creatureBase), Creature::determineWeakness(baseDamage, creatureBase));
	 
	std::cout << "The creature is a " << newEnemy->returnType() << "." << std::endl;
	std::cout << "They have a total of " << newEnemy->returnHealth() << " hit points. With a total of " << newEnemy->returnDamage() << " damage points." << std::endl;
}

void validCommand() {
	std::cout << "Not a valid command." << std::endl;
}


