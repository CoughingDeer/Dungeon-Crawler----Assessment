#include "StringUtility.h"

/*
* -----------------------------------------------------------------
* |	Creature Construction C++ Script
* | Holds all the scripting for constructing and managing creatures
* -----------------------------------------------------------------
*/

const std::string creatureIdentifierList[10] = {
			"Cockroach",
			"Slug",
			"Rat",
			"Crab",
			"Possum",
			"Pigeon",
			"Squirrel",
			"Bat",
			"Tarantula",
			"Fat Tick"
};

const std::string creatureLimbSegment[7] = {
	"Head",
	"Leg",
	"Arm",
	"Talon",
	"Claw",
	"Attena",
	"Mass"
};

class Creature {
	protected:
		std::string name;
		std::string creatureType;
		int health;
		int damage;
		float dmgMltp;

	public:
	
	//Public storage container - contains a list of every available creature in game

	//Base Constructor
		Creature() {
			name = "Unknown Name";
			health = 0;
			damage = 0;
			dmgMltp = 0;
		};

		//Class Methods

		//Asks for the players name- set's it to the Player class's creature name
		//Nevermind this ones static
		static std::string askForPlayerName() {
			std::string playerName;

			std::cout << "Choose the title your newfound cretin will hold." << std::endl; std::cout << " " << std::endl;
			std::getline(std::cin, playerName);

			return playerName;
		}

		//Randomizes the base stats of the creature
		static std::string randomizeCreatureBase() {

			//Takes the time
			srand(time(0));

			//Randomizes the base of a creature
			int chooseRandomPreset = rand() % 10;
			std::string returnCreature = creatureIdentifierList[chooseRandomPreset];

			return returnCreature;
		};

		static int determineWeakness(int statBase, std::string creatureBase) {

			srand(time(0));

			int randomBase = rand() % statBase;
			return ((String::Length(creatureBase)) + randomBase);

		}

		//Creates a creature once other functions are called
		void createCreature(std::string setName, std::string setType, int setHealth, int setDamage) {
			name = setName;
			creatureType = setType;
			health = setHealth;
			damage = setDamage;
		}

		void killCreature(int setHealth) {
			health = setHealth;
		}

		//The dastardly return functions
		//Replace with pointers

		std::string returnName() {
			return name;
		}

		std::string returnType() {
			return creatureType;
		}

		int returnHealth() {
			return health;
		}

		int returnDamage() {
			return damage;
		}
};

class Limb : public Creature {
	public:

		Limb() {
			name = "NOLIMB";
		}

		void createLimbs(std::string setLimbName, int setLimbHealth, int setLimbDamage) {
			name = setLimbName;
			health = setLimbHealth;
			damage = setLimbDamage;
		}

		void renameLimb(std::string setLimbBack) {
			name = setLimbBack;
		}

		void takeDamage(int setHealthDamage, int setDamage) {
			health = setHealthDamage - setDamage;
		}
};

static void createFullSegments(Creature& manageCreature, Limb manageLimbs[3][3]) {
	//Manages the limbs

	int multiArraySize = 3;
	int limbCount = 0;
	std::string creatureAppend;

	for (int rows = 0; rows < multiArraySize; rows++) {
		for (int columns = 0; columns < multiArraySize; columns++) {

			//Randomly selects a number between zero & one
			bool randomDetermine = rand() % 2;

			//Checks if the number returned is one - True
			if (randomDetermine) {

				//Randomizes a limb from the Limb Segment Container
				std::string saveSegment = creatureLimbSegment[rand() % 7];

				//Appends the Players creature type to the segment the player has 
				creatureAppend = String::Append(manageCreature.returnType(), saveSegment);

				/* Creates the players Limbs
				* Loops through the array and sets the Limbs name, health points, & damage points
				*/
				manageLimbs[rows][columns].createLimbs(creatureAppend, Creature::determineWeakness(10, saveSegment), Creature::determineWeakness(5, saveSegment));
				limbCount++;
			}
			//Checks if the number retured is 0 - false
			else if (!randomDetermine) {

				//If the limb logic is false - skips the loop and sets that limb slot to "NOLIMB" (Placeholder)
				continue;
			}
		}
	}

	std::cout << "The total amount of appedages this creature was born with was " << limbCount << "." << std::endl; String::spaceBetween();
};

static void attackingSegmentLoop(Creature& attackingCreature, Creature& recievingCreature, Limb attackingLimbs[3][3], Limb recievingLimbs[3][3]) {
	int multiArraySize = 3;
	std::string placeHolder = "NOLIMB";
	int limbCount = 0;
	int rippedOffLimb = 0;
	
		for (int rows = 0; rows < multiArraySize; rows++) {
			for (int columns = 0; columns < multiArraySize; columns++) {
				if (recievingLimbs[rows][columns].returnName() != placeHolder) {
					limbCount++;
				}

				if (attackingLimbs[rows][columns].returnName() == placeHolder) {
					continue;
				}
				else if (recievingLimbs[rows][columns].returnName() == placeHolder) {
					continue;
				}
				else {
					std::cout << limbCount << std::endl;
					std::cout << attackingCreature.returnName() << " attacks the " << recievingLimbs[rows][columns].returnName() << " with their " << attackingLimbs[rows][columns].returnName() << "!" << std::endl;
					std::cout << "The " << attackingLimbs[rows][columns].returnName() << " deals a whopping " << attackingLimbs[rows][columns].returnDamage() << " hit points!" << std::endl; String::spaceBetween();

					recievingLimbs[rows][columns].takeDamage(recievingLimbs[rows][columns].returnHealth(), attackingLimbs[rows][columns].returnDamage()); String::spaceBetween();

					if (recievingLimbs[rows][columns].returnHealth() <= 0) {
						std::cout << "You've ripped off the " << recievingLimbs[rows][columns].returnName(); String::spaceBetween();
						recievingLimbs[rows][columns].renameLimb(placeHolder);

						rippedOffLimb++;

						if (rippedOffLimb == limbCount) {
							recievingCreature.killCreature(-10);
							std::cout << "You killed the creature!" << std::endl; String::spaceBetween();
						}
					}
					else {
						std::cout << "This limb now stands at " << recievingLimbs[rows][columns].returnHealth() << " hit points." << std::endl; String::spaceBetween();
					}
				}

			}
		}
	}