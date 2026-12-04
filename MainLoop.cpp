#include "CreatureConstruction.cpp"

/*
* ASSESSMENT ONE - DUNGEON CRAWLER
* Updated 9/25/26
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

//Temporary place of commands - also testing out smart pointers

Creature Player;
Limb PlayerLimbs[3][3];

Limb EnemyLimbs[3][3];

std::string acceptUserInput;

void GameIntroduction();
void CreatePlayerCreature();
void GameLoop();
void ExploreForward();
void Battle();
static void createFullSegments(Creature& manageCreature, Limb manageLimbs[3][3]);
static void attackingSegmentLoop(Creature& attackingCreature, Creature& recievingCreature, Limb attackingLimbs[3][3], Limb recievingLimbs[3][3]);
void ExitGame();

std::unique_ptr<std::string> AcceptCommand = std::make_unique<std::string>("y");
std::unique_ptr<std::string> RefuseCommand = std::make_unique<std::string>("n");
std::unique_ptr<std::string> ExploreCommand = std::make_unique<std::string>("e");
std::unique_ptr<std::string> RestCommand = std::make_unique<std::string>("r");
std::unique_ptr<std::string> CheckCommand = std::make_unique<std::string>("c");
std::unique_ptr<std::string> QuitCommand = std::make_unique<std::string>("q");
std::unique_ptr<std::string> AttackCommand = std::make_unique<std::string>("a");
std::unique_ptr<std::string> DefendCommand = std::make_unique<std::string>("d");

/*
* -------------------------------------------------------------------------
* | Main Section
* | Includes the introduction to the games setting - GameIntroduction()
* | Includes the player creation logic - CreatePlayerCreature()
* | Includes the core game loop - GameLoop()
* | Includes the seperate Exploration command function - ExploreForward()
* | Includes the Battle game loop logic - Battle()
* | Includes the Resting mechanic logic - Rest()
* | Includes a function that exits out of the game - ExitGame()
* -------------------------------------------------------------------------
*/

//The main() function 
//Does the main stuff like starting the game
//Kinda important I guess
int main() {


	GameIntroduction();
	return 0;
}

/*
* -----------------------------------------------
* | The Game Introduction
* | Includes the beginning introduction text
* | Creates the Players creature
* | Then checks a command list to begin the game
* -----------------------------------------------
*/
void GameIntroduction() {

	//The Basic Game Introduction
	std::cout << "Wasting Away" << std::endl;
	std::cout << "A Game Developed by Kaelen Oran" << std::endl; String::spaceBetween();

	std::cout << "You awake as a small creature; clawing and tearing your way out of putrid filth." << std::endl;
	std::cout << "The world around you is harsh and toxic, with puddles of waste and ash surrounding you." << std::endl;
	std::cout << "Even through the horrors ahead - you must evolve to become stronger. Survive the wastes and wear the limbs of your enemies." << std::endl; String::spaceBetween();

	CreatePlayerCreature();

	std::cout << "Would you like to continue? [y/n]" << std::endl; String::spaceBetween();

	std::cin >> acceptUserInput; String::spaceBetween();

	if (String::equalTo(String::toLower(acceptUserInput), *AcceptCommand)) {
		std::cout << "May the wastes ahead have mercy upon you." << std::endl; String::spaceBetween();
		GameLoop();
	}
	else if (String::equalTo(String::toLower(acceptUserInput), *RefuseCommand)) {
		ExitGame();
	}

}

/*
* ----------------------------------------------------
* | The Player Creation Logic
* | Creates both the Player character & introductions
* | Multidimensional Arrays >:(
* ----------------------------------------------------
*/

void CreatePlayerCreature() {
	srand(time(0));

	//Local Variable - Contains the total amount of limbs the Player creature has
	int limbCount = 0;

	//Local Variable - Stores the randomized creature within this function instance (to avoid function repeats)
	std::string playerStorage = Creature::randomizeCreatureBase();

	//Local Variable Initialization
	std::string creatureAppend;

	/* Creates the Player Character -
	*  Asks for the players name then sets that as the player's name
	*  Stores the Creature Type
	*  Calculates & stores the total amount of Health Points the Player has
	*  Calculates & stores the total amount of Damage Points the Player has
	*/
	Player.createCreature(Creature::askForPlayerName(), playerStorage, Creature::determineWeakness(15, playerStorage), Creature::determineWeakness(10, playerStorage)); String::spaceBetween();

	std::cout << "You crawl out of your pond as nothing more than a measly " << Player.returnType() << " named " << Player.returnName() << "." << std::endl;
	std::cout << "Your base body has " << Player.returnHealth() << " health points." << std::endl;
	std::cout << "Your base body has " << Player.returnDamage() << " damage points." << std::endl; String::spaceBetween();

	//Creates the limbs of the player
	createFullSegments(Player, PlayerLimbs);
}

/*
* -------------------------------------------------------
* | The main Game Loop
* | Holds the logic for the main loop & all smaller loops
* | Also holds the logic for commands
* -------------------------------------------------------
*/

void GameLoop() {

	//Stores the Players kills
	int creatureKillCount = 0;

	//Game Continuation Intro
	std::cout << "You crawl out from your shelter to face the world ahead." << std::endl;
	std::cout << "It's terrifying - but someone little like you must evolve." << std::endl;
	std::cout << "Evolve by collecting the limbs of other creatures." << std::endl; String::spaceBetween();

	//This loop is practically infinite because this game is infinte
	//Only stops when the game is quitted out

	while (creatureKillCount != -1) {
		std::cout << "What will you do now, " << Player.returnName() << "?" << std::endl; String::spaceBetween();

		//The basic command list
		std::cout << "Explore [e]" << std::endl;
		std::cout << "Rest [r]" << std::endl;
		std::cout << "Check Body [c]" << std::endl;
		std::cout << "Quit Game [q]" << std::endl; String::spaceBetween();

		std::cin >> acceptUserInput; String::spaceBetween();

		//Checks the players inputs to this functions command list
		if (String::equalTo(String::toLower(acceptUserInput), *ExploreCommand)) {
			ExploreForward();
		}
		else if (String::equalTo(String::toLower(acceptUserInput), *RestCommand)) {
			std::cout << "Rest";
		}
		else if (String::equalTo(String::toLower(acceptUserInput), *CheckCommand)) {
			std::cout << "Check Body";
		}
		else if (String::equalTo(String::toLower(acceptUserInput), *QuitCommand)) {
			ExitGame();
		};
	}
}

/*
* ------------------------------------------------------------------
* | The Exploration Function
* | Holds the logic for when a player chooses to explore via command
* ------------------------------------------------------------------
*/
void ExploreForward() {
	srand(time(0));

	std::cout << "You explore forward..." << std::endl; String::spaceBetween();

	//Randomly chooses a number between zero & one
	int encounterChance = rand() % 2;

	//If the number is one - true - starts a battle with another creature
	if (encounterChance) {
		std::cout << "You encountered another creature!" << std::endl; String::spaceBetween();
		Battle();
	}
	//If the number is zero - false - the player finds nothing and goes back to the main game loop
	else if (!encounterChance) {
		std::cout << "You found nothing." << std::endl; String::spaceBetween();
	}
}

/*
* -------------------------------------------------------------------------------
* | The Battle Function
* | Runs the logic for creating a random creature and the battle loop
* | The player & the random creature fights with their limbs until someone loses
* | If the player wins, they get to take a random limb
* -------------------------------------------------------------------------------
*/

void Battle() {
	//Local Variable Initialization
	std::string creatureBase = Creature::randomizeCreatureBase();
	std::string creatureAppend;

	int limbCounter = 0;;

	int baseHealth = 15;
	int baseDamage = 10;

	//POINTERS!!!!!!!!!!
	//Points to the creature class to create a new enemy creature instead of creating one - saves us from having to save space permanently for temporary enemies
	//Deletes at the end of battle & creates a new temporary enemy everytime this function is ran

	Creature* newEnemy = new Creature;

	//Honestly I didn't know pointing to a Class Method from a Class Pointer created that little arrow pointer, thats pretty cool
	newEnemy->createCreature("Enemy", creatureBase, Creature::determineWeakness(baseHealth, creatureBase), Creature::determineWeakness(baseDamage, creatureBase));
	 
	std::cout << "The creature is a " << newEnemy->returnType() << "." << std::endl;
	std::cout << "They have a total of " << newEnemy->returnHealth() << " hit points. With a total of " << newEnemy->returnDamage() << " damage points." << std::endl;

	//Creates the limbs of the enemy
	createFullSegments(*newEnemy, EnemyLimbs);

	std::cout << "Easy pickings." << std::endl; String::spaceBetween();

	while (!(newEnemy->returnHealth() < 0)) {
		std::cout << "How will you defend yourself, " << Player.returnName() << "?" << std::endl;

		std::cout << "Attack [a]" << std::endl;
		std::cout << "Defend [d]" << std::endl; String::spaceBetween();

		std::cin >> acceptUserInput; String::spaceBetween();

		if (String::equalTo(String::toLower(acceptUserInput), *AttackCommand)) {
			attackingSegmentLoop(Player, *newEnemy, PlayerLimbs, EnemyLimbs);
		}
		else if (String::equalTo(String::toLower(acceptUserInput), *DefendCommand)) {
			std::cout << "Defend";
		}
	}
}


void ExitGame() {
	std::cout << "Exiting Game...";
	exit(0);
}


