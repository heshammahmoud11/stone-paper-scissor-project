#include<iostream>
#include<cmath>
#include<cstdlib>
using namespace std;

enum enGameChoice {stone = 1, paper = 2, scissor = 3};
enum enWinner {player = 1, computer = 2, draw = 3};


struct stRoundInfo
{
  short roundNumber = 0;
  enGameChoice  playerChoice;
  enGameChoice computerChoice;
  enWinner winner;
  string winnerName;

};

struct stGameResults
{
  short gameRounds = 0;
  short playerWinTimes = 0;
  short computerWinTimes = 0;
  short drawTimes = 0;
  enWinner gameWinner;
  string winnerName = "";
};

//------------------------------------------------------------

int getRandomNumber(int start, int end)
{
  return rand() % (end - start + 1) + start;
}

string winnerName(enWinner winner)
{
  string arrWinnerName[3] = {"Player", "computer", "No Winner"};
  return arrWinnerName[winner - 1]; 
}

enWinner whoWinTheRound(stRoundInfo roundInfo)
{
  if(roundInfo.playerChoice == roundInfo.computerChoice)
  {
    return enWinner::draw;
  }


  switch(roundInfo.playerChoice)
  {
    case enGameChoice::stone :
      if(roundInfo.computerChoice == enGameChoice::paper)
      {
        return enWinner::computer;
      }
      break;
    case enGameChoice::paper :
      if(roundInfo.computerChoice == enGameChoice::scissor)
      {
        return enWinner::computer;
      }
      break; 
    case enGameChoice::scissor :
      if(roundInfo.computerChoice == enGameChoice::stone)
      {
        return enWinner::computer;
      }
      break;
  }

  // If you reach here ==> This mean the Player is the winner.

  return enWinner::player;
}


string choiceName(enGameChoice choice)
{
  string arrGameChoices[3]  = {"Stone", "Paper", "Scissor"};
  return arrGameChoices[choice - 1] ;
}

void setWinnerScreenColor(enWinner winner)
{
  switch(winner)
  {
    case enWinner::player :
      system("color 2F"); // turn screen to green color.
      break;
    case enWinner::computer :
      system("color 4F"); // turn screen to red.
      cout << "\a"; 
      break;
    default :
       system("color 6F"); // Turn screen to yellow.
       break;
  }
}


void printRoundResults(stRoundInfo roundInfo)
{
  cout << "\n--------------Round [" << roundInfo.roundNumber << "]------------\n\n";
  cout << "Player Choice: "<< choiceName(roundInfo.playerChoice) << endl;
  cout << "Computer Choice: "<< choiceName(roundInfo.computerChoice) << endl;
  cout << "Round Winner:  [" << roundInfo.winnerName << "] \n";
  cout << "------------------------------------------\n"<< endl;
  
  
}

enWinner whoWonTheGame(short playerWinTimes, short computerWinTimes)
{
  if(playerWinTimes > computerWinTimes)
       return enWinner::player;
  else if(computerWinTimes > playerWinTimes)
       return enWinner::computer;
  else 
      return enWinner::draw;
}

stGameResults fillGameResults(int gameRounds, short playerWinTimes, short computerWinTimes, short drawTimes)
{
  stGameResults gameResults;

  gameResults.gameRounds = gameRounds;
  gameResults.playerWinTimes = playerWinTimes;
  gameResults.computerWinTimes = computerWinTimes;
  gameResults.drawTimes = drawTimes; 
  gameResults.gameWinner = whoWonTheGame(playerWinTimes, computerWinTimes);
  gameResults.winnerName = winnerName(gameResults.gameWinner);

  return gameResults;


}

enGameChoice readPlayerChoice()
{
  short choice = 1;
  do
  {
    cout << "\nYour Choice : [1]:Stone, [2]:Paper, [3]:Scissor ?";
    cin >> choice;
  } while (choice < 1 || choice > 3);

  return (enGameChoice)choice;
  
}

enGameChoice getComputerChoice()
{
  return (enGameChoice)getRandomNumber(1, 3);
}


stGameResults playGame(short roundsNumber)
{
  stRoundInfo roundInfo; 
  short playerWinTimes = 0, computerWinTimes = 0, drawTimes = 0; 

  for(short i = 1; i  <= roundsNumber; i++)
  {
    cout << "\nRound [" << i << "] begins:\n";
    roundInfo.roundNumber = i;
    roundInfo.playerChoice = readPlayerChoice();
    roundInfo.computerChoice = getComputerChoice();
    roundInfo.winner = whoWinTheRound(roundInfo);
    roundInfo.winnerName = winnerName(roundInfo.winner);

    // Start Increase Win/Draw Counters.

    if(roundInfo.winner == enWinner::player)
      playerWinTimes++;
    else if(roundInfo.winner == enWinner::computer)
      computerWinTimes++;
    else
      drawTimes++;
    

    printRoundResults(roundInfo);
    
  }

  return fillGameResults(roundsNumber, playerWinTimes, computerWinTimes, drawTimes);
}

string Tabs(short tabsNumber)
{
  string t = "";

  for(int i = 1 ; i < tabsNumber; i++)
  {
    t = t + "\t";
    cout << t;
  }

  return t;
}


void showGameOverScreen()
{
  cout << Tabs(2) << "_______________________________________________________________\n\n";
  cout << Tabs(2) <<                      "G A M E  O V E R\n";
  cout << Tabs(2) << "_______________________________________________________________\n\n";
}

void showFinalGameResults(stGameResults gameResults)
{
  cout << Tabs(2) << "________________________[ Game Results ]_________________________\n\n";
  cout << Tabs(2) <<  "Game Rounds        : " << gameResults.gameRounds << endl;
  cout << Tabs(2) <<  "Player Won Times   : " << gameResults.playerWinTimes << endl;
  cout << Tabs(2) <<  "Computer Won Times : " << gameResults.computerWinTimes << endl;
  cout << Tabs(2) <<  "Draw Times         : " << gameResults.drawTimes << endl;
  cout << Tabs(2) <<  "Final Winner       : " << gameResults.winnerName << endl;
  cout << Tabs(2) << "__________________________________________________________________\n\n";

  setWinnerScreenColor(gameResults.gameWinner);
}

short readHowManyRounds()
{
  short gameRounds = 1;
  do
  {
    cout << "How Many Rounds from 1 to 10\n";
    cin >> gameRounds; 

  }while(gameRounds < 1 || gameRounds > 10);

   return gameRounds;
}

void resetScreen()
{
  system("cls"); // clear screen;
  system("color 0F"); // return screen to black color;
}

void startGame()
{
  char playAgain = 'Y'; 

  do
  {
    //resetScreen(); 
    stGameResults gameResults = playGame(readHowManyRounds());
    showGameOverScreen();
    showFinalGameResults(gameResults);


    cout << endl << Tabs(3) << "Do you Want to Play Again ? Y/N ?";
    cin >> playAgain;
  } while (playAgain == 'Y' || playAgain == 'y');
  
}


int main()
{
  srand((unsigned)time(NULL));

  startGame();
  return 0;
}