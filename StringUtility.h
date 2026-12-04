#pragma once

#include <iostream>
#include <string>

#include <cstdlib>
#include <ctime>

#include <Windows.h>

#include <memory>

/*
* ---------------------------------------------------------------------------------
* |	The String Utility Class File
* |	Currently Contains:
* | EqualTo() - Compares two strings & determines if they are equal to each other
* | ToLower() - Recieves a string - returns the string as lowercase
* |	Length() - Returns the length of a given string
* | Append() - Add's a string to another string
* ---------------------------------------------------------------------------------
*/

class String {
	public:

		//Takes two strings - compares if stringOne & stringTwo are equal
		//Returns a boolean
		static bool equalTo(std::string stringOne, std::string stringTwo) {
			return stringOne == stringTwo ? true : false;
		}

		//Takes a string - returns all the characters as lowercase
		//Returns a string
		static std::string toLower(std::string stringToLower) {
			for (int charCount = 0; charCount < stringToLower.length(); charCount++) {
				stringToLower[charCount] = tolower(stringToLower[charCount]);
			}

			return stringToLower;
		}

		//Takes a string - returns the total length of the string
		//Returns a integer
		static int Length(std::string stringCheckLength) {
			int stringLength = 0;

			for (int lengthCounter = 0; lengthCounter < stringCheckLength.length(); lengthCounter++) {
				stringLength++;
			}

			return stringLength;
		}

		//Takes two strings - adds the newer string to the original string
		//Returns a string
		static std::string Append(std::string stringOriginal, std::string stringAdditive) {
			return stringOriginal + " "  + stringAdditive;
		}

		//This isn't really a utility for a string this is just a utility for sentences
		static std::string spaceBetween() {
			std::cout << " " << std::endl;
			return " ";
		}
};
