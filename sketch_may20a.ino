#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

//Joystick
#define JOY_Y A0
#define JOY_SW D4

//Game objects
int paddleX=40;
int ballX=64, ballY=32;
int ballDX=2, ballDY=-2;
int score=0;
int highScore=0;
bool gameRunning = false;
int count;

//Bricks
const int brickRows=3;
const int brickCols=8;
bool bricks[brickRows][brickCols];
int brickW=15, brickH=4;

void resetBricks(){
  for(int i=0;i<brickRows;i++){
    for(int j=0;j<brickCols;j++){
      bricks[i][j]=true;
    }
  }
}

void setup() {
  pinMode(JOY_Y, INPUT);
  pinMode(JOY_SW, INPUT_PULLUP);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.setCursor(10,25);
  display.print("Press SW to start");
  display.display();
}

void resetGame(){
  ballX = 64; ballY = 32;
  ballDX = 2; ballDY = -2;
  paddleX = 44;
  score = 0;
  resetBricks();
  gameRunning = true;
}

bool gameWin(){
  for(int i=0;i<brickRows;i++){
    for(int j=0;j<brickCols;j++){
      if(bricks[i][j]) return false;
    }
  }
  return true;
}

//Game logic
void loop(){
  if(!gameRunning){
    if(digitalRead(JOY_SW)==LOW){
      delay(200);
      resetGame();
    }
    return;
  }
  //Input
  int joy=analogRead(JOY_Y);
  if(joy<450) paddleX-=4;
  else if(joy>550) paddleX+=4;
  if(paddleX<0) paddleX=0;
  if(paddleX>SCREEN_WIDTH-40) paddleX=SCREEN_WIDTH-40;

  //Move ball
  ballX+=ballDX;
  ballY+=ballDY;

  //Bounce off wall
  if(ballX<=2 || ballX>=SCREEN_WIDTH-3) ballDX=-ballDX;
  if(ballY<=2) ballDY=-ballDY;

  //Paddle collision
  if(ballY>=58 && ballY<=62 && ballX>=paddleX && ballX<= paddleX+40){
    ballDY=-ballDY;
    ballY=58;
  }

  //Bricks collision
  for(int i=0;i<brickRows;i++){
    for(int j=0;j<brickCols;j++){
      if(bricks[i][j]){
        int bx=j*(brickW+2);
        int by=i*(brickH+2);
        if(ballX>=bx && ballX<=bx+brickW && ballY>=by && ballY<=by+brickH){
          bricks[i][j]=false;
          ballDY=-ballDY;
          score+=1;
        }
      }
    }
  }

 //Winning condition
   if(gameWin()){
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(30,20);
    display.print("YOU WON!!!");
    
    display.display();

    while (digitalRead(JOY_SW) == HIGH); // Wait until button is pressed
    delay(200);
    resetGame();
   }
  

 //Game Over
  if (ballY > SCREEN_HEIGHT) {
    gameRunning=false;
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(30, 20);
    display.print("Game Over");

    if (score > highScore) highScore = score;

    display.setCursor(10, 35);
    display.print("Score: ");
    display.print(score);

    display.setCursor(10, 45);
    display.print("High Score: ");
    display.print(highScore);

    display.setCursor(10, 55);
    display.print("Press SW to start");
    display.display();

 // Wait for SW button to be pressed
    while (digitalRead(JOY_SW) == HIGH); // Wait until button is pressed
    delay(200);
    return;// Debounce delay

  }

   // Draw everything
  display.clearDisplay();

  // Paddle
  display.fillRect(paddleX, 60, 40, 4, WHITE);

  // Ball
  display.fillCircle(ballX, ballY, 2, WHITE);

  // Bricks
  for (int i = 0; i < brickRows; i++) {
    for (int j = 0; j < brickCols; j++) {
      if (bricks[i][j]) {
        int bx = j * (brickW + 2);
        int by = i * (brickH + 2);
        display.fillRect(bx, by, brickW, brickH, WHITE);
      }
    }
  }

  // Score
  display.setTextSize(1);
  display.setCursor(0, 50);
  display.print("Score: ");
  display.print(score);

  display.display();
  delay(16); // smoother ~60 FPS frame rate
}
