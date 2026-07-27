// ------------------------------------------------------------------------------------------
// Name: David Holyoke Odell
// Class: C 1 SU25; SET151-400
// Abstract: Final Project - Census Survey Data Collector
// ------------------------------------------------------------------------------------------

// ------------------------------------------------------------------------------------------
// Includes
// ------------------------------------------------------------------------------------------
#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>
//#include<conio.h>


// ------------------------------------------------------------------------------------------
// Constants
// ------------------------------------------------------------------------------------------
	/*Basis of Poverty constants*/
const int intHOUSEHOLD_OF_1_cents = 1200000;
const int intHOUSEHOLD_OF_2_cents = 1800000;
const int intHOUSEHOLD_OF_3_cents = 2500000;
const int intHOUSEHOLD_OF_4_cents = 3000000;
const int intHOUSEHOLD_OF_5_cents = 4000000;
// const char strHamilton[] = "Hamilton";const char strButler[] = "Butler";const char strBoone[] = "Boone";const char strKenton[] = "Kenton";
const char* COUNTIES[2][2] = { {"Hamilton","Butler"},{"Boone","Kenton"} }; // learned pointer can be used to make multi-dimension array of string literals
const char* const* ppCOUNTIES = &COUNTIES[0][0]; // make a constant pointer to the constant char pointer for loops in functions
const char* STATES[2] = { "Ohio","Kentucky" };
const char* HoHRACE[5] = { "Caucasian", "African American", "Hispanic", "Asian", "Other" };
//const int intARRAY_SIZE = 8; // using constant array size to get started
const char strFileName[] = "Census Survey Data.csv"; // actual file: Census Survey Data.csv || test file: Test Data.csv

// ------------------------------------------------------------------------------------------
// User Defined Types
// ------------------------------------------------------------------------------------------
typedef struct
{
	int aintDateOfSurvey[3];	// Date of survey - [yyyy,mm,dd]
	int intState;				// Ohio = 1, Kentucky = 2
	int intCounty;				// 1 = Hamilton(OH)/Boone(KY), 2 = Butler(OH)/Kenton(KY)
	int intRaceOfHoH;			// 1 = Caucasian, 2 = African American, 3 = Hispanic, 4 = Asian, 5 = Other
	int intHouseholdSize;		// must be greater than 0
	int intIncomeOfHousehold;	// "must be greater than 0"
} udtSurveyAnswerType;

// ------------------------------------------------------------------------------------------
// Global Variables
// ------------------------------------------------------------------------------------------


// ------------------------------------------------------------------------------------------
// Prototypes
// ------------------------------------------------------------------------------------------
	// write mode
void InitializeSurveyAnswer			(udtSurveyAnswerType* pudtSurveyAnswer);
void GetSurveyAnswer				(udtSurveyAnswerType* pudtSurveyAnswer);
void GetAndValidateDateOfSurvey		(int aintDateOfSurvey[3]);
int  FigureOutTheMostDaysThisMonthCanHave(int intYear, int intMonth);
void GetAndValidateState			(int* pintState);
void GetAndValidateCounty			(int intState, int* pintCounty);
void GetAndValidateRaceOfHoH		(int* pintRaceOfHoH);
void GetAndValidateHouseholdSize	(int* pintHouseholdSize);
void GetAndValidateIncomeOfHousehold(int* pintIncomeOfHousehold);
	// display mode set up
int  GetArraySize();
int  OpenInputFile					(const char strFileName[], FILE** ppfilSurveyFile);
void CreateSurveyAnswerListArray	(udtSurveyAnswerType** ppaudtSurveyAnswerList, int intArraySize);
void InitializeSurveyAnswerList		(udtSurveyAnswerType* paudtSurveyAnswerList, int intArraySize);
void PopulateSurveyAnswerList		(udtSurveyAnswerType* paudtSurveyAnswerList, int intArraySize);
void FileDataStringToArrayStruct	(udtSurveyAnswerType* paudtSurveyAnswer, char strBuffer[]);
	// misc
int  StringLength					(char strBuffer[]);
void PrintSurveyAnswerList			(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize);
void PrintSurveyAnswer				(int intIndex, udtSurveyAnswerType udtSurveyAnswer);
void DeleteSurveyAnswerList			(udtSurveyAnswerType** ppaudtSurveyAnswerList);
	// display mode calc & print
int TotalHouseholdsSurveyed(int intArraySize);
void TotalHouseholdsSurveyed_perCounty	(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize);
void TotalHouseholdsSurveyed_perRace	(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize);
double AverageHouseholdIncome			(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize);
void AverageHouseholdIncome_bycountyandstate(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize);
void AverageHouseholdIncome_byrace	(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize);
double PercentagebelowPoverty			(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize);
void PercentagebelowPoverty_bycountyandstate(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize);
void PercentagebelowPoverty_byrace	(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize);


// ------------------------------------------------------------------------------------------
// Name: main
// Abstract: Household Income Survey for Census Bureau
// ------------------------------------------------------------------------------------------
int main()
{
	FILE* pfilSurveyFile = 0;
	//char strBuffer[100] = "";

	char chrContinue = 'Y';
	int intMode = 0;
	char chrDataChoice = '\0';

	int intArraySize = 0;
	udtSurveyAnswerType* paudtSurveyAnswerList = 0;

	do
	{
		printf("Select mode - enter [ 1 ] for Write Mode, enter [ 2 ] for Display Mode, enter [ 0 ] to exit: ");
		if (scanf(" %d", &intMode)){}

		switch (intMode)
		{
		case 1:		// Write Mode code path
			do
			{
				// primary loop for user input
				udtSurveyAnswerType udtSurveyAnswer; // declare an instance of our struct
				InitializeSurveyAnswer(&udtSurveyAnswer);
				GetSurveyAnswer(&udtSurveyAnswer); // send address of declared instance ('&') to input-gathering function
		
				pfilSurveyFile = fopen("Census Survey Data.csv", "a"); // open the file to append data from fill-out struct
			
				// fprintf each value, separated by commas for csv format
				fprintf(pfilSurveyFile, "%04d/%02d/%02d,%d,%d,%d,%d,%d\n", // ensuring month and day are always mm/dd makes post-retrieval processing easier
					udtSurveyAnswer.aintDateOfSurvey[0],
					udtSurveyAnswer.aintDateOfSurvey[1],
					udtSurveyAnswer.aintDateOfSurvey[2],
					udtSurveyAnswer.intState,
					udtSurveyAnswer.intCounty,
					udtSurveyAnswer.intRaceOfHoH,
					udtSurveyAnswer.intHouseholdSize,
					udtSurveyAnswer.intIncomeOfHousehold);

				fclose(pfilSurveyFile); // close file so that memory isn't needlessly occuppied and to avoid problems if file is accessed elsewhere

				printf("Continue entry? [ Y/N ]: ");
				if (scanf(" %c", &chrContinue)) {}
			} while (chrContinue != 'N' && chrContinue != 'n');
			
			intMode = -1;
			break; // don't forget to break, otherwise switch falls through to next case

		case 2:		// Display Mode code path

			intArraySize = GetArraySize();

			CreateSurveyAnswerListArray(&paudtSurveyAnswerList, intArraySize);

			InitializeSurveyAnswerList(paudtSurveyAnswerList, intArraySize);

			PopulateSurveyAnswerList(paudtSurveyAnswerList, intArraySize);

			// PrintSurveyAnswerList(paudtSurveyAnswerList, intArraySize); // debug reference
			do
			{
				printf("Select data to display:\n");
				printf("[ A ] for the total number of households surveyed.\n");
				printf("[ B ] for the total number of households surveyed by county and state.\n");
				printf("[ C ] for the total number of households surveyed by reported race.\n");
				printf("[ D ] for the average household income for all households surveyed.\n");
				printf("[ E ] for the average household income by state and county.\n");
				printf("[ F ] for the average household income by reported race.\n");
				printf("[ G ] for the percentage households below the poverty threshold.\n");
				printf("[ H ] for the percentage households below the poverty threshold by state and county.\n");
				printf("[ I ] for the percentage households below the poverty threshold by reported race.\n");
				printf("[ J ] to return to main menu.\n");
				printf("\t\tselection: ");
				if (scanf(" %c", &chrDataChoice)) {}
		
				switch (chrDataChoice)
				{
				case 'A':	TotalHouseholdsSurveyed(intArraySize);
								while ((chrDataChoice = getchar()) != '\n' && chrDataChoice != EOF); break; // this should clear the buffer
				case 'B':	TotalHouseholdsSurveyed_perCounty(paudtSurveyAnswerList, intArraySize);
								while ((chrDataChoice = getchar()) != '\n' && chrDataChoice != EOF); break;
				case 'C':	TotalHouseholdsSurveyed_perRace(paudtSurveyAnswerList, intArraySize);
								while ((chrDataChoice = getchar()) != '\n' && chrDataChoice != EOF); break;
				case 'D':	AverageHouseholdIncome(paudtSurveyAnswerList, intArraySize);
								while ((chrDataChoice = getchar()) != '\n' && chrDataChoice != EOF); break;
				case 'E':	AverageHouseholdIncome_bycountyandstate(paudtSurveyAnswerList, intArraySize);
								while ((chrDataChoice = getchar()) != '\n' && chrDataChoice != EOF); break;
				case 'F':	AverageHouseholdIncome_byrace(paudtSurveyAnswerList, intArraySize);
								while ((chrDataChoice = getchar()) != '\n' && chrDataChoice != EOF); break;
				case 'G':	PercentagebelowPoverty(paudtSurveyAnswerList, intArraySize);
								while ((chrDataChoice = getchar()) != '\n' && chrDataChoice != EOF); break;
				case 'H':	PercentagebelowPoverty_bycountyandstate(paudtSurveyAnswerList, intArraySize);
								while ((chrDataChoice = getchar()) != '\n' && chrDataChoice != EOF); break;
				case 'I':	PercentagebelowPoverty_byrace(paudtSurveyAnswerList, intArraySize);
								while ((chrDataChoice = getchar()) != '\n' && chrDataChoice != EOF); break;
				case 'J': intMode = -1; printf("\n");//continue;
				}
			} while (chrDataChoice != 'A' && chrDataChoice != 'B' && chrDataChoice != 'C' &&
				chrDataChoice != 'D' && chrDataChoice != 'E' && chrDataChoice != 'F' &&
				chrDataChoice != 'G' && chrDataChoice != 'H' && chrDataChoice != 'I' && chrDataChoice != 'J');

			DeleteSurveyAnswerList(&paudtSurveyAnswerList);

			break;

		default: break;
		}

	} while (intMode != 0 && intMode != 1 && intMode != 2);

	printf("Exiting program...\n");
	return 0;
}

// Name: Get Array Size
// Abstract: determines array size needed by looping through lines in the file
int GetArraySize()
{
	FILE* pfilSurveyFile = 0;
	int intArraySize = 0;
	char strBuffer[100] = "";

	if (OpenInputFile(strFileName, &pfilSurveyFile) == 1)
	{
		do
		{
			// read each line in file
			if (fgets(strBuffer, sizeof(strBuffer), pfilSurveyFile) == NULL) { break; }

			// print out line to screen
			// printf("%s", strBuffer);

			intArraySize += 1;
		} while (feof(pfilSurveyFile) == 0);
	}

	fclose(pfilSurveyFile);

	return intArraySize;
}

// Name: Open Input File
// Abstract: open the input file for reading
int OpenInputFile(const char strFileName[], FILE** ppfilSurveyFile)
{
	int intResultFlag = 0;

	*ppfilSurveyFile = fopen(strFileName, "r");

	if (*ppfilSurveyFile != 0)
	{
		intResultFlag = 1;
	}
	else 
	{
		printf("Error opening %s for reading!\n", strFileName);
	}

	return intResultFlag;
}

// Name: Create SurveyAnswer List Array
// Abstract: create an array of size equal to the number of lines read from the file
void CreateSurveyAnswerListArray(udtSurveyAnswerType** ppaudtSurveyAnswerList, int intArraySize)
{
	*ppaudtSurveyAnswerList = /*(int*)*/malloc(sizeof(udtSurveyAnswerType) * intArraySize);
}

// Name: Initialize SurveyAnswer List
// Abstract: intitializes all the SurveyAnsweres in the List
void InitializeSurveyAnswerList(udtSurveyAnswerType* paudtSurveyAnswerList, int intArraySize)
{
	int intIndex = 0;

	for (intIndex = 0; intIndex < intArraySize; intIndex += 1)
	{
		InitializeSurveyAnswer(&paudtSurveyAnswerList[intIndex]);
	}
}

// Name: Initialize Survey
// Abstract: prepares a Survey struct by setting values to 0
void InitializeSurveyAnswer(udtSurveyAnswerType* pudtSurveyAnswer)
{
	pudtSurveyAnswer->aintDateOfSurvey[0] = 0;
	pudtSurveyAnswer->aintDateOfSurvey[1] = 0;
	pudtSurveyAnswer->aintDateOfSurvey[2] = 0;
	pudtSurveyAnswer->intState = 0;
	pudtSurveyAnswer->intCounty = 0;
	pudtSurveyAnswer->intRaceOfHoH = 0;
	pudtSurveyAnswer->intHouseholdSize = 0;
	pudtSurveyAnswer->intIncomeOfHousehold = 0;
}

// Name: Get Survey Answer
// Abstract: gets a set of survey answers
void GetSurveyAnswer(udtSurveyAnswerType* pudtSurveyAnswer)
{
	// declare holding variables
	int aintDateOfSurvey[3] = {0,0,0};
	int intState = 0;
	int intCounty = 0;
	int intRaceOfHoH = 0;
	int intHouseholdSize = 0;
	int intIncomeOfHousehold = 0;

	// call get&validate functions for each entry
	GetAndValidateDateOfSurvey(aintDateOfSurvey);
	GetAndValidateState(&intState);
	GetAndValidateCounty(intState, &intCounty);
	GetAndValidateRaceOfHoH(&intRaceOfHoH);
	GetAndValidateHouseholdSize(&intHouseholdSize);
	GetAndValidateIncomeOfHousehold(&intIncomeOfHousehold);

	// use pointer(->) to passed mem address to send variable contents to matching struct entry
	pudtSurveyAnswer->aintDateOfSurvey[0] = aintDateOfSurvey[0];
	pudtSurveyAnswer->aintDateOfSurvey[1] = aintDateOfSurvey[1];
	pudtSurveyAnswer->aintDateOfSurvey[2] = aintDateOfSurvey[2];
	pudtSurveyAnswer->intState = intState;
	pudtSurveyAnswer->intCounty = intCounty;
	pudtSurveyAnswer->intRaceOfHoH = intRaceOfHoH;
	pudtSurveyAnswer->intHouseholdSize = intHouseholdSize;
	pudtSurveyAnswer->intIncomeOfHousehold = intIncomeOfHousehold;
}

// Name: Get and Validate Date of Survey
// Abstract: scans for input of the appropriate format to form date date
void GetAndValidateDateOfSurvey(int aintDateOfSurvey[3])
{
	int intTheMostDaysThisMonthCanHave = 0;
	do
	{
		printf("Year of survey (1900 to 2025):\n");
		if (scanf("%d", &aintDateOfSurvey[0])) {}
	} while (aintDateOfSurvey[0] < 1900 || aintDateOfSurvey[0] > 2025);

	do
	{
		printf("Month of survey (as a whole number, 1 to 12):\n");
		if (scanf("%d", &aintDateOfSurvey[1])) {}
	} while (aintDateOfSurvey[1] < 1 || aintDateOfSurvey[1] > 12);

	intTheMostDaysThisMonthCanHave = FigureOutTheMostDaysThisMonthCanHave(aintDateOfSurvey[0], aintDateOfSurvey[1]);

	do
	{
		printf("Calendar date of survey (day of month, 1 to %d):\n", intTheMostDaysThisMonthCanHave);
		if (scanf("%d", &aintDateOfSurvey[2])) {}
	} while (aintDateOfSurvey[2] < 1 || aintDateOfSurvey[2] > intTheMostDaysThisMonthCanHave);
}

// Name: Get and Validate Date of Survey
// Abstract: returns number of days in a given month in a given year
// Thirty days hath September, April, June, and November, etc.
int FigureOutTheMostDaysThisMonthCanHave(int intYear, int intMonth)
{
	int intThisMany = 0;

	switch (intMonth)
	{
	case 1: case 3: case 5: case 7: case 8: case 10: case 12: intThisMany = 31;break;
	case 4: case 6: case 9: case 11: intThisMany = 30;break;
	case 2:
		if (intYear % 4 == 0) { intThisMany = 29; }
		else { intThisMany = 28; }
		break;
	}

	return intThisMany;
}

// Name: Get and Validate State
// Abstract: scans for input of the appropriate format for State data
void GetAndValidateState(int* pintState)
{
	do
	{
		printf("State - enter [ 1 ] for Ohio, enter [ 2 ] for Kentucky:\n");
		if (scanf("%d", pintState)) {}
	}while (*pintState != 1 && *pintState != 2);
}

// Name: Get and Validate County
// Abstract: scans for input of the appropriate format for County data
void GetAndValidateCounty(int intState, int* pintCounty)
{
	switch (intState)
	{
	case 1:
		do
		{
			printf("County - enter [ 1 ] for %s, enter [ 2 ] for %s:\n", COUNTIES[0][0], COUNTIES[0][1]);
			if (scanf("%d", pintCounty)) {}
		} while (*pintCounty != 1 && *pintCounty != 2);
		break;
	case 2:
		do
		{
			printf("County - enter [ 1 ] for %s, enter [ 2 ] for %s:\n", COUNTIES[1][0], COUNTIES[1][1]);
			if (scanf("%d", pintCounty)) {}
		} while (*pintCounty != 1 && *pintCounty != 2);
		break;
	}
}

// Name: Get and Validate Race of HoH
// Abstract: scans for input of the appropriate format for head of household's ethnic ID data
void GetAndValidateRaceOfHoH(int* pintRaceOfHoH)
{
	do
	{
		printf("Race of head of household -\n");
		printf("\t1 for Caucasian\n\t2 for African American\n\t3 for Hispanic\n\t4 for Asian\n\t5 for Other:\n");
		if (scanf("%d", pintRaceOfHoH)) {}
	} while (*pintRaceOfHoH != 1 && *pintRaceOfHoH != 2 && *pintRaceOfHoH != 3 && *pintRaceOfHoH != 4 && *pintRaceOfHoH != 5);
}

// Name: Get and Validate Household Size
// Abstract: scans for input of the appropriate format for household size
void GetAndValidateHouseholdSize(int* pintHouseholdSize)
{
	char chrCorrection = '\0';
	do
	{
		printf("Household size - enter number of persons residing in household:\n");
		printf("(household must have at least 1 member)\n");
		if (scanf("%d", pintHouseholdSize)) {}

		if (*pintHouseholdSize > 15)
		{
			printf("Household size entered as: %d\n",*pintHouseholdSize);
			printf("Is this correct? [ Y/N ]:\n");
			if (scanf(" %c", &chrCorrection)) {}

			if (chrCorrection != 'Y' && chrCorrection != 'y')
			{
				*pintHouseholdSize = 0;
			}
		}

	} while (*pintHouseholdSize < 1);
}

// Name: Get and Validate Income of Household
// Abstract: scans for input of the appropriate format for household income
void GetAndValidateIncomeOfHousehold(int* pintIncomeOfHousehold)
{
	do
	{
		printf("Household income - enter household's total income in dollars:\n");
		printf("(to the nearest dollar; household must have at least $1 in income)\n");
		if (scanf("%d", pintIncomeOfHousehold)) {}
	} while (*pintIncomeOfHousehold < 1);
}

// Name: Populate Survey Answer List
// Abstract: receives pointer to dynamically sized array and iteratively copies file's lines into strings
void PopulateSurveyAnswerList(udtSurveyAnswerType* paudtSurveyAnswerList, int intArraySize)
{
	int intIndex = 0;

	FILE* pfilSurveyFile = 0;
	char strBuffer[100] = "";

	if (OpenInputFile(strFileName, &pfilSurveyFile) == 1)
	{
		do
		{
			if (fgets(strBuffer, sizeof(strBuffer), pfilSurveyFile) == NULL) { break; }

			// debug print out line to screen
			// printf("%s", strBuffer);

			FileDataStringToArrayStruct(&paudtSurveyAnswerList[intIndex], strBuffer);

			intIndex += 1;

		} while (feof(pfilSurveyFile) == 0);
	}

	fclose(pfilSurveyFile);

}

// Name: File Data String to Array Struct
// Abstract: parses and handles the file's line strings to be stored in the struct array
void FileDataStringToArrayStruct(udtSurveyAnswerType* paudtSurveyAnswer, char strBuffer[])
{
	const int PLACE = 10;
	const int ASCII_Num = 48;
	// holder variables
	int aintDateOfSurvey[3] = { 0,0,0 };
	int intState = 0;
	int intCounty = 0;
	int intRaceOfHoH = 0;
	int intHouseholdSize = 0;
	int intIncomeOfHousehold = 0;

	int aintFieldHolders[8] =
	{ aintDateOfSurvey[0],
		aintDateOfSurvey[1],
		aintDateOfSurvey[2],
		intState,
		intCounty,
		intRaceOfHoH,
		intHouseholdSize,
		intIncomeOfHousehold };

	int intIndex = 0;
	int intIndex_Field = 7; // 8 fields of data in string, 7 commas or slashes
	int intIndex_Place = 0;

	intIndex = StringLength(strBuffer) - 1;
	intIndex -= 1; // to account for csv data having carriage returns at end

	while (intIndex >= 0)
	{
		int intInteger = 0;
		int intPower_Index = 0;
		int intPlace = 1;

		intInteger += (int)strBuffer[intIndex];
		intInteger -= ASCII_Num;
		for (intPower_Index = intIndex_Place;intPower_Index > 0;intPower_Index -= 1) { intPlace *= PLACE; }
		intInteger *= intPlace;

		aintFieldHolders[intIndex_Field] += intInteger;
		// printf("%d\n", aintFieldHolders[intIndex_Field]);

		intIndex -= 1;
		intIndex_Place += 1;

		if (strBuffer[intIndex] == ',' || strBuffer[intIndex] == '/')
		{
			intIndex_Field -= 1;
			intIndex -= 1;
			intIndex_Place = 0;
			// printf("\n");
		}
	}

	paudtSurveyAnswer->aintDateOfSurvey[0] = aintFieldHolders[0];
	paudtSurveyAnswer->aintDateOfSurvey[1] = aintFieldHolders[1];
	paudtSurveyAnswer->aintDateOfSurvey[2] = aintFieldHolders[2];
	paudtSurveyAnswer->intState = aintFieldHolders[3];
	paudtSurveyAnswer->intCounty = aintFieldHolders[4];
	paudtSurveyAnswer->intRaceOfHoH = aintFieldHolders[5];
	paudtSurveyAnswer->intHouseholdSize = aintFieldHolders[6];
	paudtSurveyAnswer->intIncomeOfHousehold = aintFieldHolders[7];

}

// Name: String Length
// Abstract: returns the length of a string
int StringLength(char strBuffer[])
{
	int intIndex = 0;

	while (strBuffer[intIndex] != 0)
	{
		intIndex += 1;
	}
	return intIndex;
}


// Name: Print Survey Answer List
// Abstract: print all the Addresses
void PrintSurveyAnswerList(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize)
{
	int intIndex = 0;

	for (intIndex = 0; intIndex < intArraySize; intIndex += 1)
	{
		PrintSurveyAnswer(intIndex, audtSurveyAnswerList[intIndex]);
	}
}


// Name: Print Survey Answer
// Abstract: print all the structure field values
void PrintSurveyAnswer(int intIndex, udtSurveyAnswerType udtSurveyAnswer)
{
	printf("\n");
	printf("SURVEY #%4d -----------------------------------------\n", intIndex + 1);
	printf("\tYear		: %4d\n", udtSurveyAnswer.aintDateOfSurvey[0]);
	printf("\tMonth		: %2d\n", udtSurveyAnswer.aintDateOfSurvey[1]);
	printf("\tDay		: %2d\n", udtSurveyAnswer.aintDateOfSurvey[2]);
	printf("\tState		: %1d\n", udtSurveyAnswer.intState);
	printf("\tCounty		: %1d\n", udtSurveyAnswer.intCounty);
	printf("\tHoH Race	: %1d\n", udtSurveyAnswer.intRaceOfHoH);
	printf("\tState		: %d\n", udtSurveyAnswer.intHouseholdSize);
	printf("\tZip Code	: %d\n", udtSurveyAnswer.intIncomeOfHousehold);
}

// Name: Total Households Surveyed
// Abstract: prints the number of households surveyed based on the file size
int TotalHouseholdsSurveyed(int intArraySize)
{
	printf("Total Households Surveyed: %d\n", intArraySize);
	printf("\n");
	return intArraySize;
}

// Name: Total Households Surveyed per County
// Abstract: prints the number of households surveyed in each county
void TotalHouseholdsSurveyed_perCounty(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize)
{
	int intIndex = 0;
	int aintCounties[4] = {0,0,0,0}; // if this needed to be made dynamic later, the list-creator could be tweaked to do it

	// loop and sort to calculate
	for (intIndex = 0; intIndex < intArraySize; intIndex += 1)
	{
		switch (audtSurveyAnswerList[intIndex].intState)
		{
		case 1: switch (audtSurveyAnswerList[intIndex].intCounty)
				{ case 1: aintCounties[0] += 1; break; 
				  case 2: aintCounties[1] += 1; break; }
			break;
		case 2: switch (audtSurveyAnswerList[intIndex].intCounty)
				{ case 1: aintCounties[2] += 1; break;
				  case 2: aintCounties[3] += 1; break; }
			  break;
		}
	}
	// print trying to use pointer arithmetic for const names array
	for (intIndex = 0; intIndex < (sizeof(aintCounties)/sizeof(int)); intIndex += 1)
	{
		printf("%s : %d\n",*(ppCOUNTIES + intIndex), aintCounties[intIndex]);
	}
	printf("\n");
}

// Name: Total Households Surveyed
// Abstract: prints the number of households surveyed reporting each racial category
void TotalHouseholdsSurveyed_perRace(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize)
{
	int intIndex = 0;
	int aintIDOptions[5] = { 0,0,0,0,0 };

	// loop and sort to calculate
	for (intIndex = 0; intIndex < intArraySize; intIndex += 1)
	{
		switch (audtSurveyAnswerList[intIndex].intRaceOfHoH)
		{
		case 1: aintIDOptions[0] += 1; break;
		case 2: aintIDOptions[1] += 1; break;		
		case 3: aintIDOptions[2] += 1; break;		
		case 4: aintIDOptions[3] += 1; break;
		case 5: aintIDOptions[4] += 1; break;
		}
	}
	
	for (intIndex = 0; intIndex < (sizeof(aintIDOptions) / sizeof(int)); intIndex += 1)
	{
		printf("%s : %d\n", HoHRACE[intIndex], aintIDOptions[intIndex]);
	}

	printf("\n");
}

// Name: Average Household Income
// Abstract: prints the average of all surveyed households' income
double AverageHouseholdIncome(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize)
{
	int intIndex = 0;
	int intTotal = 0;
	double dblAverage = 0;

	for (intIndex = 0; intIndex < intArraySize; intIndex += 1)
	{
		intTotal += 100 * audtSurveyAnswerList[intIndex].intIncomeOfHousehold;
	}

	dblAverage = (double)(intTotal/intArraySize);
	dblAverage /= 100;
	
	// print
	printf("Average income of Households Surveyed: %.2f\n", dblAverage);

	printf("\n");
	return dblAverage;
}

// Name: Average Household Income by County and State
// Abstract: prints the average of surveyed households' income, broken down by state and county
void AverageHouseholdIncome_bycountyandstate(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize)
{
	int intIndex = 0;
	int aintStates_Households[2] = { 0,0 };		  double adblStates_AvgIncomes[2] = { 0,0 };
	int aintCounties_Households[4] = { 0,0,0,0 }; double adblCounties_AvgIncomes[4] = { 0,0,0,0 };

	// loop and sort to calculate
	for (intIndex = 0; intIndex < intArraySize; intIndex += 1)
	{
		switch (audtSurveyAnswerList[intIndex].intState)
		{
		case 1: aintStates_Households[0] += 1;
				adblStates_AvgIncomes[0] += 100.0*audtSurveyAnswerList[intIndex].intIncomeOfHousehold;
			switch (audtSurveyAnswerList[intIndex].intCounty)
				{
					case 1: aintCounties_Households[0] += 1;
								adblCounties_AvgIncomes[0] += 100.0*audtSurveyAnswerList[intIndex].intIncomeOfHousehold;
								break;
					case 2: aintCounties_Households[1] += 1;
								adblCounties_AvgIncomes[1] += 100.0*audtSurveyAnswerList[intIndex].intIncomeOfHousehold;
								break;
				}
		break;
		case 2: aintStates_Households[1] += 1;
				adblStates_AvgIncomes[1] += 100.0 * audtSurveyAnswerList[intIndex].intIncomeOfHousehold;
			switch (audtSurveyAnswerList[intIndex].intCounty)
				{
					case 1: aintCounties_Households[2] += 1;
								adblCounties_AvgIncomes[2] += 100.0*audtSurveyAnswerList[intIndex].intIncomeOfHousehold;
								break;
					case 2: aintCounties_Households[3] += 1;
								adblCounties_AvgIncomes[3] += 100.0*audtSurveyAnswerList[intIndex].intIncomeOfHousehold;
								break;
				}
		break;
		}
	}

	for (intIndex = 0; intIndex < (sizeof(aintStates_Households) / sizeof(int)); intIndex += 1)
	{
		adblStates_AvgIncomes[intIndex] /= (100.0 * aintStates_Households[intIndex]);
	}

	for (intIndex = 0; intIndex < (sizeof(aintCounties_Households) / sizeof(int)); intIndex += 1)
	{
		adblCounties_AvgIncomes[intIndex] /= (100.0 * aintCounties_Households[intIndex]);
	}

	printf("Average household income by state and county:\n");
	printf("%s : %.2f\n", STATES[0], adblStates_AvgIncomes[0]);
	printf("\t%s : %.2f\n", COUNTIES[0][0], adblCounties_AvgIncomes[0]);
	printf("\t%s : %.2f\n", COUNTIES[0][1], adblCounties_AvgIncomes[1]);

	printf("%s : %.2f\n", STATES[1], adblStates_AvgIncomes[1]);
	printf("\t%s : %.2f\n", COUNTIES[1][0], adblCounties_AvgIncomes[2]);
	printf("\t%s : %.2f\n", COUNTIES[1][1], adblCounties_AvgIncomes[3]);
	
	printf("\n");
}

// Name: Average Household Income by Race
// Abstract: prints the average of surveyed households' income by ethic ID of head of household
void AverageHouseholdIncome_byrace(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize)
{
	int intIndex = 0;
	int aintIDOptions_Households[5] = { 0,0,0,0,0 }; double adblIDOptions_AvgIncomes[5] = { 0,0,0,0,0 };

	// loop and sort to calculate
	for (intIndex = 0; intIndex < intArraySize; intIndex += 1)
	{
		switch (audtSurveyAnswerList[intIndex].intRaceOfHoH)
		{
		case 1: aintIDOptions_Households[0] += 1;
				adblIDOptions_AvgIncomes[0] += 100.0 * audtSurveyAnswerList[intIndex].intIncomeOfHousehold;
				break;
		case 2: aintIDOptions_Households[1] += 1;
				adblIDOptions_AvgIncomes[1] += 100.0 * audtSurveyAnswerList[intIndex].intIncomeOfHousehold;
				break;
		case 3: aintIDOptions_Households[2] += 1;
				adblIDOptions_AvgIncomes[2] += 100.0 * audtSurveyAnswerList[intIndex].intIncomeOfHousehold;
				break;
		case 4: aintIDOptions_Households[3] += 1;
				adblIDOptions_AvgIncomes[3] += 100.0 * audtSurveyAnswerList[intIndex].intIncomeOfHousehold;
				break;
		case 5: aintIDOptions_Households[4] += 1;
				adblIDOptions_AvgIncomes[4] += 100.0 * audtSurveyAnswerList[intIndex].intIncomeOfHousehold;
				break;
		}
	}

	printf("Average income by head of household ethnic identification:\n");
	for (intIndex = 0; intIndex < (sizeof(aintIDOptions_Households) / sizeof(int)); intIndex += 1)
	{
		adblIDOptions_AvgIncomes[intIndex] /= 100.0 * aintIDOptions_Households[intIndex];
		printf("%s : %.2f\n", HoHRACE[intIndex], adblIDOptions_AvgIncomes[intIndex]);
	}

	printf("\n");
}

// Name: Percentage below Poverty
// Abstract: prints the ratio of all surveyed households falling below the poverty threshold
double PercentagebelowPoverty(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize)
{
	int intIndex = 0;
	int intBelow_Poverty = 0;
	int intAbove_Poverty = 0;
	int intPovertyLine = 0;
	int intIncome = 0;

	for (intIndex = 0; intIndex < intArraySize; intIndex += 1)
	{
		intIncome = 100*audtSurveyAnswerList[intIndex].intIncomeOfHousehold;

		switch (audtSurveyAnswerList[intIndex].intHouseholdSize)
		{
		case 1: intPovertyLine = intHOUSEHOLD_OF_1_cents; break;
		case 2: intPovertyLine = intHOUSEHOLD_OF_2_cents; break;
		case 3: intPovertyLine = intHOUSEHOLD_OF_3_cents; break;
		case 4: intPovertyLine = intHOUSEHOLD_OF_4_cents; break;
		case 5:
		default: intPovertyLine = intHOUSEHOLD_OF_5_cents; break;
		}

		if (intIncome < intPovertyLine) { intBelow_Poverty += 1; }
		if (intIncome >= intPovertyLine) { intAbove_Poverty += 1; }
	}

	// print
	printf("Of %d total households surveyed,\n", intArraySize);
	printf("\t%d above poverty line, %d below;\n", intAbove_Poverty, intBelow_Poverty);
	printf("\t%.4f%% above, %.4f%% below.\n", 100.0*(double)intAbove_Poverty/intArraySize, 100.0 * (double)intBelow_Poverty/intArraySize);

	printf("\n");
	return 100.0 * (double)intBelow_Poverty / intArraySize;
}

// Name: Percentage below Poverty by county and state
// Abstract: prints the ratio of surveyed households falling below the poverty threshold sorted by state and county
void PercentagebelowPoverty_bycountyandstate(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize)
{
	int intIndex = 0;
	int intPovertyLine = 0;
	int intIncome = 0;
	int aintStates_County_Households[2][2] = { {0,0},{0,0} };
	int aintPovertyLineAboveBelow[2][2][2] = {{{0,0},{0,0}},{{0,0},{0,0}}};
	int intState = 0; int intCounty = 0; int intPopHolder_total = 0; int intPopHolder_subsect = 0;

	// loop and sort to calculate
	for (intIndex = 0; intIndex < intArraySize; intIndex += 1)
	{
		intIncome = 100 * audtSurveyAnswerList[intIndex].intIncomeOfHousehold;
		intState = audtSurveyAnswerList[intIndex].intState - 1;
		intCounty = audtSurveyAnswerList[intIndex].intCounty - 1;

		aintStates_County_Households[intState][intCounty] += 1;

		switch (audtSurveyAnswerList[intIndex].intHouseholdSize)
		{
		case 1: intPovertyLine = intHOUSEHOLD_OF_1_cents; break;
		case 2: intPovertyLine = intHOUSEHOLD_OF_2_cents; break;
		case 3: intPovertyLine = intHOUSEHOLD_OF_3_cents; break;
		case 4: intPovertyLine = intHOUSEHOLD_OF_4_cents; break;
		case 5:
		default: intPovertyLine = intHOUSEHOLD_OF_5_cents; break;
		}

		if (intIncome < intPovertyLine)
		{ aintPovertyLineAboveBelow[intState][intCounty][0] += 1; }
		if (intIncome >= intPovertyLine)
		{ aintPovertyLineAboveBelow[intState][intCounty][1] += 1; }
	}

	// print
	printf("Poverty by state and county:\n");
	intState = 0;
	intPopHolder_total = aintStates_County_Households[intState][0] + aintStates_County_Households[intState][1];
	printf("%s : %d total households, ", STATES[intState], intPopHolder_total);
	intPopHolder_subsect = aintPovertyLineAboveBelow[intState][0][0] + aintPovertyLineAboveBelow[intState][1][0];
	printf("%d below poverty line ", intPopHolder_subsect);
	printf("(%.4f%%)\n", 100.0*intPopHolder_subsect / intPopHolder_total);

	intCounty = 0;
	intPopHolder_total = aintStates_County_Households[intState][intCounty];
	printf("\t%s : %d total households, ", COUNTIES[intState][intCounty], intPopHolder_total);
	intPopHolder_subsect = aintPovertyLineAboveBelow[intState][intCounty][0];
	printf("\t%d below poverty line ", intPopHolder_subsect);
	printf("\t(%.4f%%)\n", 100.0 * intPopHolder_subsect / intPopHolder_total);

	intCounty = 1;
	intPopHolder_total = aintStates_County_Households[intState][intCounty];
	printf("\t%s : %d total households, ", COUNTIES[intState][intCounty], intPopHolder_total);
	intPopHolder_subsect = aintPovertyLineAboveBelow[intState][intCounty][0];
	printf("\t%d below poverty line ", intPopHolder_subsect);
	printf("\t(%.4f%%)\n", 100.0 * intPopHolder_subsect / intPopHolder_total);

	intState = 1;
	intPopHolder_total = aintStates_County_Households[intState][0] + aintStates_County_Households[intState][1];
	printf("%s : %d total households, ", STATES[intState], intPopHolder_total);
	intPopHolder_subsect = aintPovertyLineAboveBelow[intState][0][0] + aintPovertyLineAboveBelow[intState][1][0];
	printf("%d below poverty line ", intPopHolder_subsect);
	printf("(%.4f%%)\n", 100.0*intPopHolder_subsect / intPopHolder_total);

	intCounty = 0;
	intPopHolder_total = aintStates_County_Households[intState][intCounty];
	printf("\t%s : %d total households, ", COUNTIES[intState][intCounty], intPopHolder_total);
	intPopHolder_subsect = aintPovertyLineAboveBelow[intState][intCounty][0];
	printf("\t%d below poverty line ", intPopHolder_subsect);
	printf("\t(%.4f%%)\n", 100.0 * intPopHolder_subsect / intPopHolder_total);

	intCounty = 1;
	intPopHolder_total = aintStates_County_Households[intState][intCounty];
	printf("\t%s : %d total households, ", COUNTIES[intState][intCounty], intPopHolder_total);
	intPopHolder_subsect = aintPovertyLineAboveBelow[intState][intCounty][0];
	printf("\t%d below poverty line ", intPopHolder_subsect);
	printf("\t(%.4f%%)\n", 100.0 * intPopHolder_subsect / intPopHolder_total);

	printf("\n");
}

// Name: Percentage below Poverty by Race
// Abstract: prints the ratio of surveyed households falling below the poverty threshold sorted by ethnic ID of HoH
void PercentagebelowPoverty_byrace(udtSurveyAnswerType audtSurveyAnswerList[], int intArraySize)
{
	int intIndex = 0;
	int intPovertyLine = 0;
	int intIncome = 0; int intRaceOfHoH = 1;
	int aintIDOptions_Households_BelowPov[5][2] = { {0,0},{0,0},{0,0},{0,0},{0,0} };

	for (intIndex = 0; intIndex < intArraySize; intIndex += 1)
	{
		intIncome = 100*audtSurveyAnswerList[intIndex].intIncomeOfHousehold;
		intRaceOfHoH = audtSurveyAnswerList[intIndex].intRaceOfHoH;

		switch (audtSurveyAnswerList[intIndex].intHouseholdSize)
		{
		case 1: intPovertyLine = intHOUSEHOLD_OF_1_cents; break;
		case 2: intPovertyLine = intHOUSEHOLD_OF_2_cents; break;
		case 3: intPovertyLine = intHOUSEHOLD_OF_3_cents; break;
		case 4: intPovertyLine = intHOUSEHOLD_OF_4_cents; break;
		case 5:
		default: intPovertyLine = intHOUSEHOLD_OF_5_cents; break;
		}

		switch (intRaceOfHoH)
		{
		case 1: aintIDOptions_Households_BelowPov[0][0] += 1; break;
		case 2: aintIDOptions_Households_BelowPov[1][0] += 1; break;
		case 3: aintIDOptions_Households_BelowPov[2][0] += 1; break;
		case 4: aintIDOptions_Households_BelowPov[3][0] += 1; break;
		case 5: aintIDOptions_Households_BelowPov[4][0] += 1; break;
		}

		if (intIncome < intPovertyLine) { aintIDOptions_Households_BelowPov[intRaceOfHoH - 1][1] += 1; }
	}

	// print
	 printf("Households below poverty line by head of household ethnic identification:\n");
	 for (intIndex = 0; intIndex < (sizeof(aintIDOptions_Households_BelowPov) / (sizeof(int)*2)); intIndex += 1)
	{
		int intPop_total = aintIDOptions_Households_BelowPov[intIndex][0];
		int intPop_subsect = aintIDOptions_Households_BelowPov[intIndex][1];
		printf("%s : %d total households, %d below poverty line (%.4f%%)\n",
			HoHRACE[intIndex], intPop_total, intPop_subsect,  100.0*intPop_subsect/intPop_total);
	}

	printf("\n");
}


// Name: Delete Survey answer list
// Abstract: frees the memory allocated to the array and resets the head pointer to 0
void DeleteSurveyAnswerList(udtSurveyAnswerType** ppaudtSurveyAnswerList)
{
	//printf("Freeing memory allocated to array.\n");
	free(*ppaudtSurveyAnswerList);
	//printf("Zero-ing out array head pointer.\n");
	*ppaudtSurveyAnswerList = 0;
}