#define VRX A0
#define VRY A1
#define SW 6
#include <TicTacToeDisplay.h>
TicTacToeDisplay display; 

const int DEAD = 60;
bool locked = false; //pressed down
int lastSW = HIGH;
const char* dir = "CENTER";

int board[9] = {0}; 
int currentPlayer = 1; 
int currentSquare = 0;
bool gameOver = false;

void setup() {
  // put your setup code here, to run once:
  display.begin();
  display.drawBoard();
  
  //clear and erase the entire screen
  display.clearScreen();
  delay(1000);
  
  display.drawBoard(); 
  delay(500);
  for(int i = 0; i<9; i++){
    display.selectSquare(i);
    delay(200);
  }

  for(int i = 0; i<9; i++){
    display.deselectSquare(i);
    delay(200);
  }
  delay(4000);
  pinMode(SW, INPUT_PULLUP);
  Serial.begin(9600);
}


void loop() {
  if (gameOver) return;

  display.selectSquare(currentSquare);

  int sw = digitalRead(SW);


  if (lastSW == HIGH && sw == LOW) {
    
    if (board[currentSquare] == 0) {
      if (currentPlayer == 1) {
        display.drawX(currentSquare);
        board[currentSquare] = 1;
      } else {
        display.drawO(currentSquare);
        board[currentSquare] = 2;
      }

      int winner = checkWin();
      if (winner != 0) {
        gameOver = true;

        display.flashScreen();   

        if (winner == 1)
          display.drawLargeText("X Wins!");
        else if (winner == 2)
          display.drawLargeText("O Wins!");
        else
          display.drawLargeText("Tie!");

        return;
      }

      // Switch player
      currentPlayer = (currentPlayer == 1) ? 2 : 1;
    }
  }

  lastSW = sw;

  // Read joystick
  int x = analogRead(VRX) - 512;
  int y = analogRead(VRY) - 512;

  display.deselectSquare(currentSquare);

  if (abs(x) > DEAD || abs(y) > DEAD) {
    if (abs(x) > abs(y)) {
      if (x > 0) currentSquare++;   
      else currentSquare--;        
    } else {
      if (y > 0) currentSquare += 3; // DOWN
      else currentSquare -= 3;       // UP
    }

    // Keep in bounds
    if (currentSquare < 0) currentSquare = 0;
    if (currentSquare > 8) currentSquare = 8;

    delay(200); 
  }

}
int checkWin() {
  int wins[8][3] = {
    {0,1,2},{3,4,5},{6,7,8},
    {0,3,6},{1,4,7},{2,5,8}, 
    {0,4,8},{2,4,6}          
  };

  for (int i = 0; i < 8; i++) {
    int a = wins[i][0];
    int b = wins[i][1];
    int c = wins[i][2];

    if (board[a] != 0 &&
        board[a] == board[b] &&
        board[b] == board[c]) {

  
      display.drawVictoryLine(a, c);

      return board[a]; 
    }
  }

  bool full = true;
  for (int i = 0; i < 9; i++) {
    if (board[i] == 0) full = false;
  }

  if (full) return 3; // tie

  return 0;
}