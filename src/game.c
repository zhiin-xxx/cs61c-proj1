#include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "snake_utils.h"

/* Helper function definitions */
static void set_board_at(game_t *game, unsigned int row, unsigned int col, char ch);
static bool is_tail(char c);
static bool is_head(char c);
static bool is_snake(char c);
static char body_to_tail(char c);
static char head_to_body(char c);
static unsigned int get_next_row(unsigned int cur_row, char c);
static unsigned int get_next_col(unsigned int cur_col, char c);
static void find_head(game_t *game, unsigned int snum);
static char next_square(game_t *game, unsigned int snum);
static void update_tail(game_t *game, unsigned int snum);
static void update_head(game_t *game, unsigned int snum);

/* Task 1 */
#define ROW 18
#define COL 20
#define SNK 1
game_t *create_default_game() {
  game_t* gm=(game_t*)malloc(sizeof(game_t));
  gm->num_rows=ROW;
  gm->num_snakes=SNK;
  //棋盘
  gm->board=(char**)malloc(gm->num_rows*sizeof(char*));
  for(int i=0;i<gm->num_rows;i++)
    gm->board[i]=(char*)malloc(COL+2);
  for (int i = 0; i < gm->num_rows; i++) {
      for (int j = 0; j < COL; j++) {
          gm->board[i][j] = ' ';
      }
  }
  for(int i=0;i<COL;i++) {
    gm->board[0][i]='#';
    gm->board[gm->num_rows-1][i]='#';
  }
  for(int i=0;i<gm->num_rows;i++){
    gm->board[i][0]='#';
    gm->board[i][COL-1]='#';
    gm->board[i][COL]='\n';
    gm->board[i][COL+1]='\0';

  }
 
  //蛇
  snake_t* sn=(snake_t*)malloc(sizeof(snake_t));
  sn->head_row=2;
  sn->head_col=4;
  sn->tail_row=2;
  sn->tail_col=2;
  sn->live=1;
  gm->snakes=sn;
  
  //放置到棋盘上
  gm->board[2][2]='d';
  gm->board[2][3]='>';
  gm->board[2][4]='D';
  gm->board[2][9]='*';

   
  return gm;
}

/* Task 2 */
void free_game(game_t *game) {
  free(game->snakes);
  for(int i=0;i<game->num_rows;i++) free(game->board[i]);
  free(game->board);
  free(game);
  return;
}

/* Task 3 */
void print_board(game_t *game, FILE *fp) {
  for(int i=0;i<game->num_rows;i++){
    fprintf(fp,"%s",game->board[i]);
  }
  return;
}

/*
  Saves the current game into filename. Does not modify the game object.
  (already implemented for you).
*/
void save_board(game_t *game, char *filename) {
  FILE *f = fopen(filename, "w");
  print_board(game, f);
  fclose(f);
}

/* Task 4.1 */

/*
  Helper function to get a character from the board
  (already implemented for you).
*/
char get_board_at(game_t *game, unsigned int row, unsigned int col) { return game->board[row][col]; }

/*
  Helper function to set a character on the board
  (already implemented for you).
*/
static void set_board_at(game_t *game, unsigned int row, unsigned int col, char ch) {
  game->board[row][col] = ch;
}

/*
  Returns true if c is part of the snake's tail.
  The snake consists of these characters: "wasd"
  Returns false otherwise.
*/
static bool is_tail(char c) {
  // TODO: Implement this function.
  return c=='w' || c=='a' || c=='s' ||c=='d';
}

/*
  Returns true if c is part of the snake's head.
  The snake consists of these characters: "WASDx"
  Returns false otherwise.
*/
static bool is_head(char c) {
  // TODO: Implement this function.
    return c=='W' || c=='A' || c=='S' ||c=='D' ||c=='x';

}

static bool is_body(char c) {
  // TODO: Implement this function.
  return c=='^' ||c=='<' ||c=='>' ||c=='v';
}
/*
  Returns true if c is part of the snake.
  The snake consists of these characters: "wasd^<v>WASDx"
*/
static bool is_snake(char c) {
  // TODO: Implement this function.
  return is_tail(c) ||is_head(c) ||is_body(c);
}

/*
  Converts a character in the snake's body ("^<v>")
  to the matching character representing the snake's
  tail ("wasd").
*/
static char body_to_tail(char c) {
  switch(c){
    case '^':
      c='w';
      break;
    case '<':
      c='a';
      break;
    case 'v':
      c='s';
      break;
    case '>':
      c='d';
      break;
    default:c='?';
  }
  return c;
}

/*
  Converts a character in the snake's head ("WASD")
  to the matching character representing the snake's
  body ("^<v>").
*/
static char head_to_body(char c) {
   switch(c){
    case 'W':
      c='^';
      break;
    case 'A':
      c='<';
      break;
    case 'S':
      c='v';
      break;
    case 'D':
      c='>';
      break;
    default:c='?';
  }
  return c;
}

/*
  Returns cur_row + 1 if c is 'v' or 's' or 'S'.
  Returns cur_row - 1 if c is '^' or 'w' or 'W'.
  Returns cur_row otherwise.
*/
static unsigned int get_next_row(unsigned int cur_row, char c) {
   if(c=='v'||c=='s'||c=='S') return cur_row+1;
   else if(c=='^'||c=='w'||c=='W') return cur_row-1;
  return cur_row;
}

/*
  Returns cur_col + 1 if c is '>' or 'd' or 'D'.
  Returns cur_col - 1 if c is '<' or 'a' or 'A'.
  Returns cur_col otherwise.
*/
static unsigned int get_next_col(unsigned int cur_col, char c) {
  if(c=='>'||c=='d'||c=='D') return cur_col+1;
  else if(c=='<'||c=='a'||c=='A') return cur_col-1;
  return cur_col;
}

/*
  Task 4.2

  Helper function for update_game. Return the character in the cell the snake is moving into.

  This function should not modify anything.
*/
#include <assert.h>
static char next_square(game_t *game, unsigned int snum) {
  snake_t* sk=&game->snakes[snum];
  char head=game->board[sk->head_row][sk->head_col];
  assert(is_head(head));
  char dir=head_to_body(head);
  unsigned int r=get_next_row(sk->head_row,dir);
  unsigned int c=get_next_col(sk->head_col,dir);
  return game->board[r][c];
}

/*
  Task 4.3

  Helper function for update_game. Update the head...

  ...on the board: add a character where the snake is moving

  ...in the snake struct: update the row and col of the head

  Note that this function ignores food, walls, and snake bodies when moving the head.
*/
static void update_head(game_t *game, unsigned int snum) {
  snake_t* sk=&game->snakes[snum];
  char head=game->board[sk->head_row][sk->head_col]; //蛇的头部
  assert(is_head(head));
  char dir=head_to_body(head); //移动方向
  unsigned int r=get_next_row(sk->head_row,dir);
  unsigned int c=get_next_col(sk->head_col,dir);
  //更新棋盘
  game->board[r][c]=head;
  game->board[sk->head_row][sk->head_col]=dir;
  //更新蛇
  sk->head_col=c;
  sk->head_row=r;
  return;
}

/*
  Task 4.4

  Helper function for update_game. Update the tail...

  ...on the board: blank out the current tail, and change the new
  tail from a body character (^<v>) into a tail character (wasd)

  ...in the snake struct: update the row and col of the tail
*/
static void update_tail(game_t *game, unsigned int snum) {
  snake_t* sk=&game->snakes[snum];
  char tail=game->board[sk->tail_row][sk->tail_col]; //蛇的尾部
  assert(is_tail(tail));
  unsigned int r=get_next_row(sk->tail_row,tail);
  unsigned int c=get_next_col(sk->tail_col,tail);
  char dir=body_to_tail(game->board[r][c]); //移动方向
  //更新棋盘
  game->board[r][c]=dir;
  game->board[sk->tail_row][sk->tail_col]=' ';
  //更新蛇
  sk->tail_row=r;
  sk->tail_col=c;
  return;
}

/* Task 4.5 */
void update_game(game_t *game, int (*add_food)(game_t *game)) {

  for(unsigned int i=0;i<game->num_snakes;i++){
    snake_t* sk=&game->snakes[i];
    char head=game->board[sk->head_row][sk->head_col]; //蛇的头部
    assert(is_head(head));
    char dir=head_to_body(head); //移动方向
    unsigned int r=get_next_row(sk->head_row,dir);
    unsigned int c=get_next_col(sk->head_col,dir);
    if(game->board[r][c]=='#' ||is_snake(game->board[r][c])){
        game->board[sk->head_row][sk->head_col]='x'; //死了
        sk->live=false;
        continue;
    }
    else if(game->board[r][c]=='*'){
      update_head(game,i); //吃掉一个水果
      add_food(game);
    }
    else{
      update_head(game,i); //前进一格
      update_tail(game,i);
    }
    
  }
  return;
}

/* Task 5.1 */
char *read_line(FILE *fp) {
  char buffer[102400];
  if(!fgets(buffer,102399,fp)){
    return NULL;
  }
  size_t sz=strlen(buffer);
  char* ret=(char*)malloc(sz+1);
  strcpy(ret,buffer);
  return ret;
}

/* Task 5.2 */
game_t *load_board(FILE *fp) {
  // TODO: Implement this function.
  game_t* gm=(game_t*)malloc(sizeof(game_t));
  gm->num_rows=0;
  size_t capacity=ROW;
  gm->board=(char**)malloc(ROW*sizeof(char*)); //当传入数组很大时会出现问题
  char* ret=NULL;
  while((ret=read_line(fp))){
    if (gm->num_rows >= capacity) {
            capacity *= 2;
            gm->board = realloc(gm->board, capacity * sizeof(char*));
            if (!gm->board) {
                perror("realloc failed");
                exit(1);
            }
        }
    gm->board[gm->num_rows++]=ret;
  }
  //蛇
  gm->num_snakes=0;
  gm->snakes=NULL;
  return gm;
}

/*
  Task 6.1

  Helper function for initialize_snakes.
  Given a snake struct with the tail row and col filled in,
  trace through the board to find the head row and col, and
  fill in the head row and col in the struct.
*/
static void find_head(game_t *game, unsigned int snum) {
  unsigned int r=game->snakes[snum].tail_row ;
  unsigned int c=game->snakes[snum].tail_col ;
  while(!is_head(game->board[r][c])){
  unsigned int nr=get_next_row(r,game->board[r][c]);
  unsigned int nc=get_next_col(c,game->board[r][c]);
    r=nr;
    c=nc;
  }
  game->snakes[snum].head_col=c;
  game->snakes[snum].head_row=r;

  return;
}

/* Task 6.2 */
#define SNKs 2
game_t *initialize_snakes(game_t *game) {
  print_board(game,stdout);
  unsigned int sz=0;
  unsigned int capacity=SNKs;
  game->snakes=(snake_t*)malloc(capacity*(sizeof(snake_t)));
  for(unsigned int i=0;i<game->num_rows;i++){
    for(unsigned int j=0;game->board[i][j]!='\n';j++){
      if(is_tail(game->board[i][j])){
        if(sz>=capacity){
          capacity *= 2;
          game->snakes=(snake_t*)realloc(game->snakes,capacity*sizeof(snake_t));
        }
        game->snakes[sz].tail_col=j;
        game->snakes[sz].tail_row=i;
        find_head(game,sz++);
      }
    }
  }
  game->num_snakes=sz;
  return game;
}
