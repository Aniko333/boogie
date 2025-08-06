/*
 * File: Boggle.cpp
 * ----------------
 * Name: [TODO: enter name here]
 * Section: [TODO: enter section leader here]
 * This file is the main starter file for Assignment #4, Boggle.
 * [TODO: extend the documentation]
 */
 
#include <iostream>
#include "gboggle.h"
#include "grid.h"
#include "gwindow.h"
#include "lexicon.h"
#include "random.h"
#include "simpio.h"




using namespace std;

/* Constants */

const int BOGGLE_WINDOW_WIDTH = 650;
const int BOGGLE_WINDOW_HEIGHT = 350;

const string STANDARD_CUBES[16]  = {
    "AAEEGN", "ABBJOO", "ACHOPS", "AFFKPS",
    "AOOTTW", "CIMOTU", "DEILRX", "DELRVY",
    "DISTTY", "EEGHNW", "EEINSU", "EHRTVW",
    "EIOSST", "ELRTTY", "HIMNQU", "HLNNRZ"
};
 
const string BIG_BOGGLE_CUBES[25]  = {
    "AAAFRS", "AAEEEE", "AAFIRS", "ADENNN", "AEEEEM",
    "AEEGMU", "AEGMNN", "AFIRSY", "BJKQXZ", "CCNSTW",
    "CEIILT", "CEILPT", "CEIPST", "DDLNOR", "DDHNOT",
    "DHHLOR", "DHLNOR", "EIIITT", "EMOTTT", "ENSSSU",
    "FIPRSY", "GORRVW", "HIPRRY", "NOOTUW", "OOOTTU"
};

/* Function prototypes */

void welcome();
void giveInstructions();

/* Main program */

void fillingGrid ( Vector<string> &cubes ) {  // this is a function for taking user preferance grids
    cout << "Enter " << cubes.size() << " six-letter strings for the cube faces: " << endl;
    
    for (int i = 0 ; i < cubes.size() ; i ++) {
        cout << "Cube " << (i + 1) << ": ";
        string letters ;
        letters = getLine();
        
        while (letters.size() != 6) {
            cout<<"please enter the correct correct size stirng" << endl;
            cout << "Cube " << (i + 1) << ": ";
             letters = getLine();
        }
        cubes[i] = toUpperCase(letters);
    }
}


void ShuffleAlgorithm (Vector<string> &cubes ) { // shuffle algorithm as described in assigment
    for (int i = 0; i < cubes.size(); i++) {
           int randomIndex = randomInteger(i, cubes.size()- 1);
           if ( i != randomIndex ) {
               string tempstr = cubes[i];
               cubes[i] = cubes[randomIndex];
               cubes[randomIndex] = tempstr;
           }
       }
}


void randomFaces (Grid<char>& board ,  Vector<string>& cubes ) { // random face of a cube
    
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4 ; col++) {
            
            int index = row * 4 + col;
            int faceIndex = randomInteger(0, 5); // 6 faces
            char cubeFace = cubes[index][faceIndex];
            
            board.set(row, col, cubeFace);
            labelCube(row, col, cubeFace); // display
            
         }
     }
}



void initializeBoggleBoard(bool userCubes , Grid<char>& board) { // creates grid
    drawBoard(4, 4) ;
    board.resize(4, 4);
    
    Vector<string> cubes;
    
    for (int i = 0; i < 16; i++) {
        cubes.add(STANDARD_CUBES[i]);
    }

    
    if (userCubes) {
        fillingGrid (cubes) ;
                
    }
    
    ShuffleAlgorithm (cubes);
    
    
   
    randomFaces (board, cubes) ;
}


bool canFormWord (Grid<char>& board, const string& word, int row, int col, Grid<bool>& visited, int index) {
    if (index == word.length()) return true;

    // Out of bounds or already visited or character mismatch
    if (!board.inBounds(row, col) || visited[row][col] || board[row][col] != word[index]) {
            return false;
        }
    
    visited[row][col] = true; // marked as already visited to not use again
    highlightCube(row, col, true);
    
    for (int i = -1 ; i <= 1 ; i++) {
        for (int j = -1 ; j <= 1 ; j++) {
            // Skip the current cell
                if (i == 0 && j == 0) continue;

                int newRow = row + i;
                int newCol = col + j;

            if (canFormWord(board, word, newRow, newCol, visited, index + 1)) { // recursive step
                    return true;
                 }
              }
           }
    
    visited[row][col] = false; // if it dot worked out it is  not visited
    
    highlightCube(row, col, false);
    
        return false;
    
    
}

void fillingTheNewGrid (Grid<bool> &grid) { // to make default as false
    for (int r = 0; r < grid.numRows(); r++) {
        for (int c = 0; c < grid.numCols(); c++) {
            grid[r][c] = false;
        }
    }
    
}


bool wordOnBoard (Grid<char>& board , string word) { // cheks if there really is such word on board
    for (int i = 0; i < board.numRows(); i++) {
            for (int j = 0; j < board.numCols(); j++) {
                Grid<bool> visited(board.numRows(), board.numCols());
                fillingTheNewGrid (visited);
                if (canFormWord(board, word, i, j , visited, 0)) {

                    return true;
                }
            }
        }
        return false;
}

void makeAllCudesWhite(Grid<char>& board ) { // makes remaining cudes white
    for (int row = 0; row < board.numRows(); row++) {
        for (int col = 0; col < board.numCols(); col++) {
            highlightCube(row, col, false);
        }
    }
}



//
Set<string> HumanTurn(Grid<char>& board, Lexicon& englishWords){ // logic for persons input
    
    Set<string> foundWords;
    
        while (true) {
            cout << "Enter a word or press Enter to finish ";
            string word = toUpperCase(getLine());
            makeAllCudesWhite( board );
    
                if (word == "") break;
    
                if (word.length() < 4) {
                    cout << "Word must be at least 4 letters long " << endl;
                }else if (!englishWords.contains(word)) {
                    cout << "That’s not a valid English word " << endl;
                } else if (foundWords.contains(word)) {
                    cout << "You've already found that word." << endl;
                }else if (!wordOnBoard(board, word)) {
                    cout << "That word can't be formed on the board." << endl;
                } else {
                    foundWords.insert(word);
                    recordWordForPlayer( word, HUMAN) ;
                }
    
      }
    return foundWords ;
}



void findAllWords(Grid<char>& board, Lexicon& lexicon, Set<string>& humanWords,
                  Set<string>& computerWords, Grid<bool>& visited,
                  int row, int col, string current)  { // program fro computer to find all the words
    
    if (!board.inBounds( row, col ) ) return;
    if (visited[row][col] ) return;
    
    current += board[row][col];
    
    if (!lexicon.containsPrefix(current)) return; // prefix optimization handling
    
    visited[row][col] = true;
    
    if (current.length() >= 4 && lexicon.contains(current) &&
        !humanWords.contains(current) && !computerWords.contains(current)) { // if word meets critersia it will be chosed
        
        computerWords.add(current);
        
        recordWordForPlayer(current, COMPUTER);
        
    }
    
    
    for (int i = -1; i <= 1; i++) { // search in neighbour cubes
        for (int j = -1; j <= 1; j++) {
            if (i != 0 || j != 0) {
                int newRow = row + i;
                int newColumn = col + j;
                findAllWords(board, lexicon , humanWords, computerWords, visited,
                             newRow , newColumn , current); // recursive call
            }
        }
    }

    visited[row][col] = false;
    

}


Set<string> computerTurn (Grid<char>& board , Lexicon& englishWords , Set<string> HumanWords) {
    Set<string> computerWords ;
    // this loops examine every cube to find a word
    for (int i = 0 ; i < board.numRows() ; i++) {
        for (int j = 0 ; j < board.numCols() ; j++) {
            Grid<bool> visited( board.numRows(), board.numCols());
            for (int row = 0; row < visited.numRows(); row++) {
                for (int col = 0; col < visited.numCols(); col++) {
                    visited[row][col] =false;
                }
            }
            findAllWords(board, englishWords, HumanWords, computerWords, visited , i , j , "");

        }
    }
    return computerWords;
    
}
                         

int main() {
    GWindow gw(BOGGLE_WINDOW_WIDTH, BOGGLE_WINDOW_HEIGHT);
    initGBoggle(gw);
    welcome();
    giveInstructions();
    
    Lexicon englishWords("EnglishWords.dat");
    Grid<char> board;
    
    bool wantToPlay = true ;
    
    while (wantToPlay){
        cout<< "if you want to use your own cubes say yes therwise no " << endl;
        string response = getLine();
        
        bool userCubes ;
        if (response == "yes"){
            userCubes = true ;
            
        }else {
            userCubes = false ;
        }
        
        initializeBoggleBoard(userCubes , board);
        
        
        cout << "your turn: " << endl;
        Set<string> HumanWords =  HumanTurn (board, englishWords);
      
        cout << "computer turn: " << endl;
        Set<string> computerWords =  computerTurn(board, englishWords , HumanWords );
        
        
        
        
        cout<< "do you want to play again? " << endl ;
        string decision  = getLine();
        
        if (decision == "yes"){
            wantToPlay = true ;
            
        }else {
            wantToPlay = false ;
        }
        
    }
    
    return 0;
}

/*
 * Function: welcome
 * Usage: welcome();
 * -----------------
 * Print out a cheery welcome message.
 */

void welcome() {
    cout << "Welcome!  You're about to play an intense game ";
    cout << "of mind-numbing Boggle.  The good news is that ";
    cout << "you might improve your vocabulary a bit.  The ";
    cout << "bad news is that you're probably going to lose ";
    cout << "miserably to this little dictionary-toting hunk ";
    cout << "of silicon.  If only YOU had a gig of RAM..." << endl << endl;
}

/*
 * Function: giveInstructions
 * Usage: giveInstructions();
 * --------------------------
 * Print out the instructions for the user.
 */

void giveInstructions() {
    cout << endl;
    cout << "The boggle board is a grid onto which I ";
    cout << "I will randomly distribute cubes. These ";
    cout << "6-sided cubes have letters rather than ";
    cout << "numbers on the faces, creating a grid of ";
    cout << "letters on which you try to form words. ";
    cout << "You go first, entering all the words you can ";
    cout << "find that are formed by tracing adjoining ";
    cout << "letters. Two letters adjoin if they are next ";
    cout << "to each other horizontally, vertically, or ";
    cout << "diagonally. A letter can only be used once ";
    cout << "in each word. Words must be at least four ";
    cout << "letters long and can be counted only once. ";
    cout << "You score points based on word length: a ";
    cout << "4-letter word is worth 1 point, 5-letters ";
    cout << "earn 2 points, and so on. After your puny ";
    cout << "brain is exhausted, I, the supercomputer, ";
    cout << "will find all the remaining words and double ";
    cout << "or triple your paltry score." << endl << endl;
    cout << "Hit return when you're ready...";
    getLine();
}

// [TODO: Fill in the rest of the code]
