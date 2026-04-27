//KACPER KOBEL
//CS 211
//PROJECT 03: SPELLING BEE
//THIS GAME IS THE BACKEND OF A NEW YORK TIMES SPELLING BEE GAME
//GOOD LUCK HAVE FUN
//SPRING 2026
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

const int MIN_HIVE_SIZE = 2;
const int MAX_HIVE_SIZE = 12;
const int MIN_WORD_LENGTH = 4;

typedef struct WordList_struct {
    char** words;
    int numWords;
    int capacity;
} WordList;
//CREATES EMPTY WORDLIST WITH CAPACTIY OF 4 Words
//NO PARAMETERS
//RETURNS A POINTER WITH ALLOCATED WORDLIST
WordList* createWordList() {
    WordList* newList = malloc(sizeof(WordList));
    newList->capacity = 4;
    newList->numWords = 0;
    newList->words = malloc(newList->capacity * sizeof(char*));

    return newList;
}
//ADDS COPY OF NEWWORD TO END OF WORDLIST
//PARAMETERS THISWORDLIST (POINTER) AND NEWWORD (ADDS TO LIST)
//void

void appendWord(WordList* thisWordList, char* newWord) {
    //---------------------------------------------------------------------
    /* TODO (Task 1-A): Write appendWord
    - adds newWord to the end of the thisWordList (malloc'ing memory and copying the string; do NOT just copy the input pointer)
    - increments thisWordList's numWords. If there is no space for the new word, reallocate with double the capacity
    - by malloc'ing new memory for the words array and freeing the old memory
    */
    if (thisWordList->numWords == thisWordList->capacity)
    {
        int newCap = thisWordList->capacity * 2;
        char** newWords = malloc(newCap *sizeof(char*));
        for (int i = 0; i < thisWordList->numWords; i++)
        {
            newWords[i] = thisWordList->words[i];
        }

        free(thisWordList->words);
        thisWordList->words = newWords;
        thisWordList->capacity = newCap;
    }
    thisWordList->words[thisWordList->numWords] = malloc(strlen(newWord) + 1);
    strcpy(thisWordList->words[thisWordList->numWords], newWord);
    thisWordList->numWords++;
}
//BUILDS A DICTIONARY, ADDS ALL WORDS, AND FINDS LENGTH OF LONGEST WORD
//FILENAME (NAME OF DICTIONARY FILE); DICTIONARYLIST (LIST TO STORE VALID WORDS); MINLENGTH (MINIMUM LENGTH OF WORDS)
//RETURNS THE LENGTH OF LONGEST VALID WORD 
int buildDictionary(char* filename, WordList* dictionaryList, int minLength) {
    //---------------------------------------------------------------------
    /* TODO (Task 1-B): Write buildDictionary
    - Opens a valid file and adds all words that are at least minLength long to the dictionaryList
    - Returns the length of the longest valid word if all goes well, -1 otherwise
    */
    FILE* filePtr = fopen(filename, "r");
    if (filePtr == NULL)
    {
        return -1;
    }
    char word[10000];
    int maxLen = 0;

    while (fscanf(filePtr, "%s", word) == 1)
    {
        int len = strlen(word);
        if (len >= minLength)
        {
            appendWord(dictionaryList, word);
            if (len > maxLen)
            {
                maxLen = len;
            }
        }
    }
    fclose(filePtr);
    return maxLen;
}
//FREES ALL ALLOCATED MEMORY OF WORDLIST
//LIST (POINTER TO WORDLIST)
//VOID
void freeWordList(WordList* list) {
    //---------------------------------------------------------------------
    /* TODO (Task 1-C): Write freeWordList
    - Frees the memory used by the WordList, both the words' char* arrays and the char** words array itself
    */
    for (int i = 0; i < list->numWords; i++)
    {
        free(list->words[i]);
    }
    free(list->words);
    free(list);
}
//SEARCHES STRING FOR A letter
//STR (STRING) ALET (LETTER THE FUNCTION IS LOOKING FOR)
//RETURNS INDEX OF THE LETTER OR -1 IF NOT FOUND
int findLetter(char* str, char aLet) {
    //---------------------------------------------------------------------
    /* TODO (Task 2-A): Write findLetter
    - Returns the index of aLet in str, if it exists
    - Otherwise returns -1
    */
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] == aLet)
        {
            return i;
        }
    }
    return -1;
}
//BUILD A HIVE BY TAKING UNIQUE LETTERS FROM STR AND STORING IN ALPHABETICAL ORDER
//STR (STRING) HIVE (OUTPUT OF STRING WITH UNIQUE LETTERS)
//VOID
void buildHive(char* str, char* hive) {
    //---------------------------------------------------------------------
    /* TODO (Task 2-B): Write buildHive
    - take each character of the string and add it to the hive in alphabetical order
    - no letter should be added twice
    - ensure that hive is null-terminated at the end
      (findLetter is helpful here)
    */
    int k = 0;
    for (char ch = 'a'; ch <= 'z'; ch++)
    {
        if (findLetter(str, ch) != -1)
        {
            hive[k] = ch;
            k++;
        }
    }
    hive[k] = '\0';
}
//COUNTS HOW MANY UNIQUE LETTERS IN A STRING
//STR (STRING)
//RETURNS NUMBER OF UNIQUE LETTERS IN STR
int countUniqueLetters(char* str) {
    //---------------------------------------------------------------------
    /* TODO (Task 3-A): Write countUniqueLetters
    - Counts and returns the number of unique letters in the input string 
      (note: this only needs to work for lower-case alpha characters, i.e. letters, for this project, 
            but it should work generally for all characters)
    */
    char seen[256];
    seen[0] = '\0';
    int count = 0;
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (findLetter(seen, str[i]) == -1)
        {
            seen[count] = str[i];
            seen[count + 1] = '\0';
            count++;
        }
    }
    return count;
}
//CREATES NEW WORDLIST OF WORDS THAT USE 1 HIVE
//DICTIONARYLIST (LIST OF WORDS) HIVESIZE (REQUIRED NUMBER OF UNIQUE LETTERS)
//RETURNS A POINTER TO A NEW WORDLIST THAT HAS MATCHING WORDS
WordList* findAllFitWords(WordList* dictionaryList, int hiveSize) {
    WordList* fitWords = createWordList();
    for (int i = 0; i < dictionaryList->numWords; i++)
    {
        if (countUniqueLetters(dictionaryList->words[i]) == hiveSize)
        {
            appendWord(fitWords, dictionaryList->words[i]);
        }
    }
    return fitWords;
}
//CHECKS IF WORD IS VALID BY SEEING IF IT CONTAINS LETTERS IN THE HIVE
//WORD (WORD TO CHECK) HIVE (HIVE OF LETTERS) REQLET (LETTER THAT MUST APPEAR)
//RETURNS TRUE IF WORD IS IN HIVE, FALSE Otherwise
bool isValidWord(char* word, char* hive, char reqLet) {
    if (findLetter(word, reqLet) == -1)
    {
        return false;
    }
    for (int i = 0; word[i] != '\0'; i++)
    {
        if (findLetter(hive, word[i]) == -1)
        {
            return false;
        }
    }
    return true;
}
//CHECKS IF A WORD USES EVERY LETTER IN HIVE AT LEAST once
//STR (WORD TO CHECK) HIVE (HIVE OF LETTERS)
//RETURNS TRUE IF STR IS A PANAGRAM OTHERWISE RETURNS FALSE
bool isPangram(char* str, char* hive) {
    //---------------------------------------------------------------------
    /* TODO (Task 4-B): Write isPangram
    - Returns true if str is a pangram (uses all the letters in hive at least once)
    - Returns false otherwise
    */
    for (int i = 0; hive[i] != '\0'; i++)
    {
        if(findLetter(str, hive[i]) == -1)
        {
            return false;
        }
    }
    return true;
}

//PRINTS HIVE AND MARKS LETTERS
//HIVE (HIVE STRING) REQLETIND (INDEX OF REQUIRED LETTER IN HIVE)
//VOID
void printHive(char* hive, int reqLetInd) {
    printf("  Hive: \"%s\"\n", hive);
    printf("         ");
    for (int i = 0; i < reqLetInd; i++) {
        printf(" ");
    }
    printf("^");
    for (int i = reqLetInd + 1; i < strlen(hive); i++) {
        printf(" ");
    }
    printf(" (all words must include \'%c\')\n\n", hive[reqLetInd]);
}
//PRINTS ALL WORDS IN WORDLIST AND MARKS PANAGRAM
//DICTIONARYLIST (FULL SET OF WORDS) SOLVEDLIST (LIST OF VALID SOLUTIONS) HIVE (HIVE OF LETTERS) REQLET (REQUIRED LETTER)
//VOID
void printList(WordList* thisWordList, char* hive) {

    //---------------------------------------------------------------------
    /* TODO (Task 4-C): Write printList
    - Outputs the words in the list 
    - Marks pangrams with asterisk and perfect pangrams with three asterisks
    - Displays score for each word as well as total score at the bottom
    See example shown below.
    Word List:
    *** (16) computer
        ( 7) compute
        ( 1) mute
     *  (17) recompute
        ( 5) comet
    Total Score: 46    
    */
    printf("  Word List:\n");
    int totScore = 0;

    int hiveSize = strlen(hive);
    for (int i = 0; i < thisWordList->numWords; i++)
    {
        char* word = thisWordList->words[i];
        int len = strlen(word);
        int score;
        if (len == 4)
        {
            score = 1;
        }
        else
        {
            score = len;
        }
        bool panagram = isPangram(word, hive);
        bool perfPanagram = panagram && (len == hiveSize);

        if(panagram)
        {
            score+=hiveSize;
        }
        totScore += score;
        if (perfPanagram)
        {
            printf("***   (%2d) %s\n", score, word);
        }
        else if (panagram)
        {
            printf(" *    (%2d) %s\n", score, word);
        }
        else
        {
            printf("      (%2d) %s\n", score, word);
        }
    }
    printf("  Total Score: %d\n", totScore);
}
//CHECKS ALL DICTIONARY WORDS AND ADDS VALID HIVE SOLUTIONS 
//DICTIONARYLIST (FULL LIST OF WORDS) SOLVEDLIST (LIST WHERE SOLUTIONS ARE KEPT) HIVE (HIVE OF LETTERS) REQLET (REQUIRED LETTER)
//VOID
void bruteForceSolve(WordList* dictionaryList, WordList* solvedList, char* hive, char reqLet) {
    for (int i = 0; i <dictionaryList->numWords; i++)
    {
        if (isValidWord(dictionaryList->words[i], hive, reqLet))
        {
            appendWord(solvedList, dictionaryList->words[i]);
        }
    }
    //---------------------------------------------------------------------
    /* TODO (Task 5-A): Write bruteForceSolve
    - Goes through each word in the dictionary and determines if that is a solution to the puzzle
    - Adds the word to solvedList if it is a solution
    */
}
//CHECKS IF PARTWORD MATCHES THE START OF fullWord
//PARTWORD (POSSIBLE PREFIX) FULLWORD (FULL WORD)
//RETURNS TRUE IF PARTWORD IS A PREFIX OF FULLWORD, OTHERWISE FALSE
bool isPrefix(char* partWord, char* fullWord) {
    for(int i = 0; partWord[i] != '\0'; i++)
    {
        if (fullWord[i] == '\0' || partWord[i] != fullWord[i])
        {
            return false;
        }
    }
    return true;
}
//DOES A BINARY SEARCH FOR AWORD IN WORDLIST AND CHECKS isPrefix
//THISWORDLIST (SORTER LIST OF WORDS) AWORD (WORD OR PREFIX SEARCHED FOR) LOIND (LOW INDEX OF SEARCH RANGE) HIIND (HIGH INDEX OF SEARCH RANGE)
//RETURNS INDEX OF AWORD IF FOUND, -1 IF VALID PREFIX, OR -99 OTHERWISE
int findWord(WordList* thisWordList, char* aWord, int loInd, int hiInd) {
    /* TODO (Task 6-B): Complete findWord
    * - Fix all the if statements that say 'if(true)' with the correct binary search cases
    */
    if (hiInd < loInd) { // Base case 2: aWord not found in words[]

        if (loInd < thisWordList->numWords && isPrefix(aWord, thisWordList->words[loInd])) { //TODO: fix the second part of this if statement
            return -1; //words match this root (partial match)
        }
        else {
            return -99; //no more words matching this root (no match)
        }
    }

    int mdInd = (hiInd + loInd) / 2;

    if (strcmp(thisWordList->words[mdInd], aWord) == 0) { // Base case 1: found tryWord at midInd
        return mdInd;
    }

    if (strcmp(aWord, thisWordList->words[mdInd]) > 0) { // Recursive case: search upper half
        return findWord(thisWordList, aWord, mdInd + 1, hiInd);
    }

    // Recursive case: search lower half
    return findWord(thisWordList, aWord, loInd, mdInd - 1);
}
//BUILDS POSSIBLE WORD FROM HIVE AND ADDS WORDS TO SOLVEDLIST
//DICTIONARYLIST (SORTED LIST OF WORDS) SOLVEDLIST (LIST OF SOLUTIONS) TRYWORD (WORD BEING MADE) HIVE (HIVE OF LETTERS) REQLET (REQUIRED LETTER)
//VOID
void findAllMatches(WordList* dictionaryList, WordList* solvedList, char* tryWord, char* hive, char reqLet) {
    int curLen = strlen(tryWord);
    if (curLen == 0)
    {
        return;
    }
    int index = findWord(dictionaryList, tryWord, 0, dictionaryList->numWords - 1);
    if (index >= 0) {
        if (isValidWord(tryWord, hive, reqLet) && curLen >= MIN_WORD_LENGTH)
        {
            appendWord(solvedList, tryWord);
        }
        tryWord[curLen] = hive[0];
        tryWord[curLen + 1] = '\0';
    }

    if (index == -1) {
        tryWord[curLen] = hive[0];
        tryWord[curLen + 1] = '\0';
    }
    else if (index == -99) {
        int pos = curLen -1;
        while (pos >= 0)
        {
            int hiveIdx = findLetter(hive, tryWord[pos]);
            if(hive[hiveIdx + 1] != '\0')
            {
                tryWord[pos] = hive[hiveIdx + 1];
                tryWord[pos + 1] = '\0';
                break;
            }
            else
            {
                tryWord[pos] = '\0';
                pos--;
            }
        }
    }

    //call recursive function here ONLY if tryWord is not empty
    if (strlen(tryWord) > 0)
    {
        findAllMatches(dictionaryList, solvedList, tryWord, hive, reqLet);
    }

}
//READS ARGUENTS AND SETS PROGRAM Settings
//ARGC (NUMBER OF ARGS) ARGV (ARRAY OF ARG STRINGS) PRANDMODE (POINTER TO FLAG) PNUMLETS (POINTER TO HIVE SIZE)
//DICTFILE (ARRAY TO STORE FILENAME) PPLAYMODE (POINTER TO PLAY MODE) pBruteForceMode (POINTER TO MODE) pSeedSelection (POINTER TO SEED SELECTION FLAG)
//RETURNS TRUE OF SETTINGS ARE VALID, OTHERWISE FALSE 
// Provided for you, to determine the program settings based on parameters
bool setSettings(int argc, char* argv[], bool* pRandMode, int* pNumLets, char dictFile[100], bool* pPlayMode, bool* pBruteForceMode, bool* pSeedSelection) {
    *pRandMode = false;
    *pNumLets = 0;
    strcpy(dictFile, "dictionary.txt");
    *pPlayMode = false;
    *pBruteForceMode = true;
    *pSeedSelection = false;
    srand((int)time(0));
    //--------------------------------------
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-r") == 0) {
            ++i;
            if (argc == i) {
                return false;
            }
            *pRandMode = true;
            *pNumLets = atoi(argv[i]);
            if (*pNumLets < MIN_HIVE_SIZE || *pNumLets > MAX_HIVE_SIZE) {
                return false;
            }
        }
        else if (strcmp(argv[i], "-d") == 0) {
            ++i;
            if (argc == i) {
                return false;
            }
            strcpy(dictFile, argv[i]);
            FILE* filePtr = fopen(dictFile, "r");
            if (filePtr == NULL) {
                return false;
            }
            fclose(filePtr);
        }
        else if (strcmp(argv[i], "-s") == 0) {
            ++i;
            if (argc == i) {
                return false;
            }
            *pSeedSelection = true;
            int seed = atoi(argv[i]);
            srand(seed);
        }
        else if (strcmp(argv[i], "-p") == 0) {
            *pPlayMode = true;
        }
        else if (strcmp(argv[i], "-o") == 0) {
            *pBruteForceMode = false;
        }
        else {
            return false;
        }
    }
    return true;
}
//PRINTS ON IF MODE IS TRUE AND OFF OTHERWISE
//MODE (BOOLEAN VALUE)
//VOID
void printONorOFF(bool mode) {
    if (mode) {
        printf("ON\n");
    }
    else {
        printf("OFF\n");
    }
}
//PRINTS YES IF MODE IS TRUE, OTHERWISE FALSE
//MODE (BOOLEAN VALUE)
//VOID
void printYESorNO(bool mode) {
    if (mode) {
        printf("YES\n");
    }
    else {
        printf("NO\n");
    }
}
//RUNS SPELLING BEE GAME BY READING SETTINGS, FILE, BUILDING HIVE, SETTING HIVE, AND PRINTING SOLUTIONS
//RETURNS 0 WHEN PROGRAM FINISHES, 1 IF INVALID COMMANDS
int main(int argc, char* argv[]) {

    printf("\n----- Welcome to the CS 211 Spelling Bee Game & Solver! -----\n\n");

    bool randMode = false;
    int hiveSize = 0;
    char dict[100] = "dictionary.txt";
    bool playMode = false;
    bool bruteForce = true;
    bool seedSelection = false;
    char hive[MAX_HIVE_SIZE + 1] = {};
    hive[0] = '\0';
    int reqLetInd = -1;
    char reqLet = '\0';


    if (!setSettings(argc, argv, &randMode, &hiveSize, dict, &playMode, &bruteForce, &seedSelection)) {
        printf("Invalid command-line argument(s).\nTerminating program...\n");
        return 1;
    }
    else {
        printf("Program Settings:\n");
        printf("  random mode = ");
        printONorOFF(randMode);
        printf("  play mode = ");
        printONorOFF(playMode);
        printf("  brute force solution = ");
        printONorOFF(bruteForce);
        printf("  dictionary file = %s\n", dict);
        printf("  hive set = ");
        printYESorNO(randMode);
        printf("\n\n");
    }

    // build word array (only words with desired minimum length or longer) from dictionary file
    printf("Building array of words from dictionary... \n");
    WordList* dictionaryList = createWordList();
    int maxWordLength = buildDictionary(dict, dictionaryList, MIN_WORD_LENGTH);
    if (maxWordLength == -1) {
        printf("  ERROR in building word array.\n");
        printf("  File not found or incorrect number of valid words.\n");
        printf("Terminating program...\n");
        return 0;
    }
    printf("   Word array built!\n\n");


    printf("Analyzing dictionary...\n");

    if (dictionaryList->numWords < 0) {
        printf("  Dictionary %s not found...\n", dict);
        printf("Terminating program...\n");
        return 0;
    }

    // end program if file has zero words of minimum desired length or longer
    if (dictionaryList->numWords == 0) {
        printf("  Dictionary %s contains insufficient words of length %d or more...\n", dict, MIN_WORD_LENGTH);
        printf("Terminating program...\n");
        return 0;
    }
    else {
        printf("  Dictionary %s contains \n  %d words of length %d or more;\n", dict, dictionaryList->numWords, MIN_WORD_LENGTH);
    }




    if (randMode) {
        printf("==== SET HIVE: RANDOM MODE ====\n");
        //find number of words in words array that use hiveSize unique letters
        WordList* fitWords = findAllFitWords(dictionaryList, hiveSize);
        int numFitWords = fitWords->numWords;
        //pick one at random
        int pickOne = rand() % numFitWords;
        char* chosenFitWord = fitWords->words[pickOne];

        //and alaphabetize the unique letters to make the letter hive
        buildHive(chosenFitWord, hive);
        freeWordList(fitWords);

        reqLetInd = rand() % hiveSize;
        reqLet = hive[reqLetInd];

    }
    else {
        printf("==== SET HIVE: USER MODE ====\n");

        printf("  Enter a single string of lower-case,\n  unique letters for the letter hive... ");
        bool validHive = false;
        char inputHive[MAX_HIVE_SIZE + 1];
        while (!validHive)
        {
            scanf("%s", inputHive);
            int len = strlen(inputHive);

            if (len < MIN_HIVE_SIZE || len > MAX_HIVE_SIZE)
            {
                printf("  HIVE ERROR: \"%s\" has invalid length;\n  valid hive size is between %d and %d, inclusive\n\n",inputHive, MIN_HIVE_SIZE, MAX_HIVE_SIZE);
                printf("  Enter a single string of lower-case,\n  unique letters for the letter hive... ");
                continue;
            }
        bool badChars = false;
        for (int i = 0; i < len; i++)
        {
            if (!islower(inputHive[i]))
            {
                badChars = true;
                break;
            }
        }
        if (badChars)
        {
            printf("  HIVE ERROR: \"%s\" contains invalid letters;\n  valid characters are lower-case alpha only\n\n",inputHive);
            printf("  Enter a single string of lower-case,\n  unique letters for the letter hive... ");
            continue;
        }
        char temp[13];
        temp[0] = '\0';
        bool dupFound = false;
        for (int i = 0; i < len; i++)
        {
            if (findLetter(temp, inputHive[i]) != -1)
            {
                dupFound = true;
                break;
            }
            temp[i] = inputHive[i];
            temp[i+1] = '\0';
        }
        if (dupFound)
        {
            printf("  HIVE ERROR: \"%s\" contains duplicate letters\n\n",inputHive);
            printf("  Enter a single string of lower-case,\n  unique letters for the letter hive... ");
            continue;
        }
        validHive = true;

        buildHive(inputHive, hive);
        hiveSize = strlen(hive);
        printf("  Enter the letter from \"%s\"\n  that is required for all words: ", hive);
        char reqInput[10];
        while (true)
        {
            scanf("%s", reqInput);
            char r = tolower(reqInput[0]);
            int idx = findLetter(hive, r);
            if (idx == -1)
            {
                printf("  HIVE ERROR: \"%s\" does not contain the character \'%c\'\n\n",hive,r);
                printf("  Enter the letter from \"%s\"\n  that is required for all words: ", hive);
            }
            else
            {
                reqLetInd = idx;
                reqLet = r;
                break;
            }
            
        }
    }
    }
    printHive(hive, reqLetInd);

    if (playMode) {
        printf("==== PLAY MODE ====\n");

        char* userWord = (char*)malloc((maxWordLength + 1) * sizeof(char));
        strcpy(userWord, "default");

        WordList* userWordList = createWordList();

        printf("............................................\n");
        printHive(hive, reqLetInd);


        printf("  Enter a word (enter DONE to quit): ");
        scanf("%s", userWord);
        printf("\n");


        while (strcmp(userWord, "DONE")) {

            bool valid = true;

            if (strlen(userWord) < MIN_WORD_LENGTH)
            {
                printf(" !!! \"%s\" is TOO SHORT (min length = %d) !!!\n", userWord, MIN_WORD_LENGTH);
                valid = false;
            }
            else
            {
                bool inDict = false;
                for (int i = 0; i < dictionaryList->numWords; i++)
                {
                    if (strcmp(dictionaryList->words[i], userWord) == 0)
                    {
                        inDict = true;
                        break;
                    }
                }
                if (!inDict)
                {
                    printf(" !!! \"%s\" is NOT a valid word in the dictionary !!!\n", userWord);
                    valid = false;
                }
                else
                {
                    bool used = false;
                    for (int i = 0; i < userWordList->numWords; i++)
                    {
                        if (strcmp(userWordList->words[i], userWord) == 0)
                        {
                            used = true;
                            break;
                        }
                    }
                    if (used)
                    {
                        printf(" !!! \"%s\" is already in your word list !!!\n", userWord);
                        valid = false;
                    }
                    else if (!isValidWord(userWord, hive, reqLet))
                    {
                        printf(" !!! \"%s\" is NOT valid for the hive !!!\n", userWord);
                        valid = false;
                    }
                }
            }


            if (valid)
            {
                appendWord(userWordList, userWord);
            }
            //---------------------------------------------------------------------
            /* TODO (Task 4-A, part 2 of 2): Validate input from the user (for play mode)
            - userWord is the input from the user (their attempted word)
            - If the word is not valid (it's too short, not in the dictionary, not valid for the hive), 
                or it has already been entered, display the appropriate error message below.
            - If the word is valid, add it to userWordList
            
            - The end of the while loop is already given to you, make sure not to remove that
            - As always, helper functions will benefit you greatly here
            */
            
            
            // Keep the code below this comment, which prints the list and the hive, and gets the next input
            printf("\n");
            printList(userWordList, hive);
            printf("............................................\n");
            printHive(hive, reqLetInd);

            printf("  Enter a word (enter DONE to quit): ");
            scanf("%s", userWord);
            printf("\n");

        }

        // Do until user enters quit request
        //  Display Hive & Word List & Current Score
        //  X Allow user to enter a word
        //  X Check if word is in dict
        //  X Check if word is a duplicate
        //  Check if word is valid for the hive
        //  If all valid, add it to word list, report score  

        freeWordList(userWordList);
        free(userWord);
    }

    printf("==== SPELLING BEE SOLVER ====\n");

    printf("  Valid words from hive \"%s\":\n", hive);
    printf("                         ");
    for (int i = 0; i < reqLetInd; i++) {
        printf(" ");
    }
    printf("^\n");

    WordList* solvedList = createWordList();

    if (bruteForce) { //find all words that work... (1) brute force
        bruteForceSolve(dictionaryList, solvedList, hive, reqLet);
    }
    else {
        char* tryWord = (char*)malloc(sizeof(char) * (maxWordLength + 1));

        tryWord[0] = hive[0];
        tryWord[1] = '\0';
        findAllMatches(dictionaryList, solvedList, tryWord, hive, reqLet);
        free(tryWord);

    }

    int longestSolvedWordLen = 0;
    for (int i = 0; i < solvedList->numWords; i++) {
        if (strlen(solvedList->words[i]) > longestSolvedWordLen) {
            longestSolvedWordLen = strlen(solvedList->words[i]);
        }
    }

    // Helpful variables
    int numValidWords = 0;
    int numPangrams = 0;
    int numPerfectPangrams = 0;
    int totScore = 0;
    int score = 0;
    bool isBingo = true;

    //---------------------------------------------------------------------
    /* TODO (Task 5-B): Display solver results
    - Display list of words solver found, noting pangrams and perfect pangrams with asterisks like printList
    - Calculate the number of valid words, number of pangrams, number of perfect pangrams, 
          total possible score, and whether there is a bingo. Save those values in the corresponding
          variables, or update the printf statements below to dispay those values
    */
    for (int i = 0; i < solvedList->numWords; i++)
    {
        char* word = solvedList->words[i];
        int len = strlen(word);

        int wordScore = (len == MIN_WORD_LENGTH) ? 1 : len;
        bool panagram = isPangram(word, hive);
        bool perfPanagram = panagram && (len == hiveSize);

        if (panagram)
        {
            wordScore += hiveSize;
        }

        totScore += wordScore;
        numValidWords++;

        if (perfPanagram)
        {
            numPerfectPangrams++;
            numPangrams++;
            printf("***   (%2d) %s\n", wordScore, word);
        }
        else if (panagram)
        {
            numPangrams++;
            printf(" *    (%2d) %s\n", wordScore, word);
        }
        else
        {
            printf("      (%2d) %s\n", wordScore, word);
        }
    }
    isBingo = true;
    for (int i = 0; i < hiveSize; i++)
    {
        bool found = false;
        for (int j = 0; j < solvedList->numWords; j++)
        {
            if(solvedList->words[j][0] == hive[i])
            {
                found = true;
                break;
            }
        }
        if (!found)
        {
            isBingo = false;
            break;
        }
    }
    // Additional results are printed here:
    printf("\n");
    printf("  Total counts for hive \"%s\":\n", hive);
    printf("                         ");
    for (int i = 0; i < reqLetInd; i++) {
        printf(" ");
    }
    printf("^\n");
    printf("    Number of Valid Words: %d\n", numValidWords);
    printf("    Number of ( * ) Pangrams: %d\n", numPangrams);
    printf("    Number of (***) Perfect Pangrams: %d\n", numPerfectPangrams);
    printf("    Bingo: ");
    printYESorNO(isBingo);
    printf("    Total Score Possible: %d\n", totScore);

    //---------------------------------------------------------------------
    /* TODO Extra credit: Display frequency table
    - Display a table showing the number of words starting with each letter and duration in a table.
    - For example, with the hive abcde and required letter e:
             Frequency Table:
             let  4  5  6  7  8
             -------------------
              a:  3  1  1  1  0
              b:  3  1  4  0  0
              c:  3  1  0  0  1
              d:  3  0  3  0  0
              e:  0  1  0  0  0
       The table shows that there are 3 words that start with a and are 4 letters long, 
       and 1 each that are 5, 6, and 7 letters long and start with a.
       Note that the lengths 4-8 are shown here because the longest word is 8 letters long,
       but that will change depending on the hive
    */


    freeWordList(dictionaryList);
    freeWordList(solvedList);
    printf("\n\n");
    return 0;
}

