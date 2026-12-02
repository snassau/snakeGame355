#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <sys/select.h>
#include <time.h>
#include <signal.h>
#include <curses.h>

#define WIDTH 30
#define HEIGHT 15

char direction = 'd';

int main()
{
    while(1){
    int x = WIDTH / 2;
    int y = HEIGHT / 2;

    int foodX;
    int foodY;

    int score = 0; // This is where score is initilized to start at 0

    int paused = 0; // tracks if game is paused 

    int snakeLength = 1; // start the snake body with one(head)

    int snakeX[100]; //array for the body 
    int snakeY[100];

    snakeX[0] = x; //setting each position to 0.
    snakeY[0] = y;

    srand(time(NULL));  // ALLOW food to spawn in random location @ start of each game

    foodX = rand() % (WIDTH - 2) + 1;
    foodY = rand() % (HEIGHT - 2) + 1;

    /* curses setup: replaces setupTerminal(), resetTerminal(), and the signal handlers */
    initscr();
    cbreak();               // no line buffering
    noecho();               // don't echo keys
    keypad(stdscr, TRUE);   // enables KEY_UP, KEY_DOWN, etc.
    curs_set(0);            // hide the cursor
    start_color();
    use_default_colors();                 // keeps your terminal's normal background
    init_pair(1, COLOR_GREEN, -1);        // pair 1: green text
    init_pair(2, COLOR_RED, -1);          // pair 2: red text
    nodelay(stdscr, TRUE);  // getch() returns ERR instead of waiting

    erase();
    mvprintw(HEIGHT / 2 - 1, 8, " THE SNAKE GAME");
    mvprintw(HEIGHT / 2 + 1, 5, "Press SPACE to Start");
    mvprintw(HEIGHT / 2 + 2, 7, "Press Q to Quit");
    
    refresh(); // Tells ncurses to REDRAW terminal screen to SEE lates change

    nodelay(stdscr, FALSE); // Makes program PAUSE and WAIT until key is PRESSED
    int startKey;
    while(1){
        startKey = getch(); // 
        if(startKey == ' ')
            break;
        if (startKey == 'q' || startKey == 'Q'){
            endwin();
            return 0;
        }
    }
    nodelay(stdscr, TRUE); // ALLOWS game to CONTINUE W/OUT waiting for INPUT


    

    while (1)
    {
        erase(); // clears the screen 

        /* Draw  the board on terminal */
        for (int r = 0; r < HEIGHT; r++)
        {
            for (int c = 0; c < WIDTH; c++)
            {
                if (r == 0 ||
                    r == HEIGHT - 1 ||
                    c == 0 ||
                    c == WIDTH - 1)
                {
                    mvaddstr(r, c * 2, "##");
                }
                else
                {
                    int bodyPart= 0;
                    for (int i = 1; i < snakeLength; i++)
                    {
                        if (r == snakeY[i] && c == snakeX[i])
                        {
                            attron(COLOR_PAIR(1)); //turn color for snake on
                            mvaddstr(r, c * 2, "O");
                            attroff(COLOR_PAIR(1)); //turn off so walls stay default color
                            bodyPart = 1;
                            break;
                        }
                    }
                    if (!bodyPart) // CONDITION CHECKS Location on terminal is NOT part of the SNAKEBODY before spawing food/other objects
                    {
                        if (r == y && c == x)
                        {
                            attron(COLOR_PAIR(1));
                            mvaddstr(r, c * 2, "O");   // DRAW SNAKE HEAD
                            attroff(COLOR_PAIR(1));
                        }
                        else if ( r == foodY && c == foodX)
                        {
                            attron(COLOR_PAIR(2));
                            mvaddstr(r, c * 2, "*"); // DRAW FOOD
                            attroff(COLOR_PAIR(2));
                        }
                    }
                }
                    
                
                
                /*empty cells since erase() has blanked them already*/
            }
        }

        mvprintw(HEIGHT + 1, 0, "Your Score: %d     Length: %d         Press P to PAUSE", score, snakeLength);
        mvprintw(HEIGHT + 3, 0, "Use W(Up) A(Left) S(Down) D(Right) to move, Q to quit");


        refresh(); //nothing appears until this is called

        int key;
        //Prevent the snake from reversing into its OWN body
        while ((key = getch()) != ERR){
            if ((key == 'w' || key == KEY_UP) && direction != 's')       direction = 'w';
            else if ((key == 's' || key == KEY_DOWN) && direction != 'w') direction = 's';
            else if ((key == 'a' || key == KEY_LEFT) && direction != 'd') direction = 'a';
            else if ((key == 'd' || key == KEY_RIGHT) && direction != 'a') direction = 'd';
            else if (key == 'p' || key == 'P'){
                paused = !paused; // SWITCHES variable to true and false every time P is pressed to continue or Pause 
            } 
            else if (key == 'q')                    direction = 'q';
        }

        if (direction == 'q')
            break;

        if (paused){ // PAUSE GAME display with process. 
            
            mvprintw(HEIGHT / 2, 8, "GAME PAUSED");
            mvprintw(HEIGHT / 2 + 1, 5, "Press P to continue");
            
            refresh();
            napms(100); // WAIT 100 MILLISECONDS then checks KEYBOARD 
            continue;
        }

        int oldX = x;
        int oldY = y;

        /* Move the head of the snake automatically */
        if (direction == 'w')
            y--;

        else if (direction == 's')
            y++;

        else if (direction == 'a')
            x--;

        else if (direction == 'd')
            x++;
        

        for (int i = snakeLength - 1; i > 0; i--) // MOVES each body segment forwars so it follows the head
        {
            snakeX[i] = snakeX[i - 1];
            snakeY[i] = snakeY[i - 1];
        }
        snakeX[0] = x; // UPDATE head position
        snakeY[0] = y;

        /* If head hits its own body, game over*/
        int hitSelf = 0;
        for (int i = 1; i < snakeLength; i++){
            if (snakeX[i] == x && snakeY[i] == y){
                hitSelf = 1;
            }
        }
        if (hitSelf){
            break;
        }
        /* If you hit the wall, game over */
        if (x == 0 ||
            x == WIDTH - 1 ||
            y == 0 ||
            y == HEIGHT - 1)
        {
            break;
        }

        /* Snake eating the dot/food */
        if (x == foodX && y == foodY)
        {
            
            score++; // Here is where the score it counted

            snakeLength++;

            int validFood = 0; // Generate FOOD where SNAKE is NOT located
            while (!validFood){
                foodX = rand() % (WIDTH - 2) + 1;
                foodY = rand() % (HEIGHT - 2) + 1;
                validFood = 1;

                for (int i = 0; i < snakeLength; i++){

                    if (foodX == snakeX[i] && foodY == snakeY[i]){ 
                        validFood = 0;
                    }
                }

                
            }
            
            
            
        }
        
        napms(150); //repalces usleep(150000);
    }

    mvprintw(HEIGHT / 2, 5, "GAME OVER! Final Score: %d", score);

    mvprintw(HEIGHT / 2 + 2, 5, "Press R to play again"); // It ask if it want to keep playing

    mvprintw(HEIGHT / 2 + 3, 5, "Press Q to quit");  // or quit the game. 

    
    refresh();

    nodelay(stdscr, FALSE);  // make getch() wait
    flushinp();              // discard leftover movement keypresses
    int choice = getch();    // wait for a key

    if (choice == 'r' || choice == 'R'){
        endwin();
        continue;
    }
    if (choice == 'q' || choice == 'Q'){
        break;
    }
    }

    endwin();
    return 0;
}
