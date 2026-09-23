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

		static int determineCreatureWeakness(int statBase, std::string creatureBase) {

			srand(time(0));

			int randomBase = rand() % statBase;
			return ((String::Length(creatureBase)) + statBase);

		}

		//Creates a creature once other functions are called
		void createCreature(std::string setName, std::string setType, int setHealth, int setDamage) {
			name = setName;
			creatureType = setType;
			health = setHealth;
			damage = setDamage;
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

		void createLimbs(std::string setLimbName, std::string setLimbType, int setLimbHealth, int setLimbDamage) {
			name = setLimbName;
			creatureType = setLimbType;
			health = setLimbHealth;
			damage = setLimbDamage;
		}

		std::string returnLimb() {
			return name;
		};
};