#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<time.h>
#include<windows.h>

#define grid 10

typedef struct {
	char shape;
	int x, y;
	int is_bullet;
	int is_meteor;
}object_2d;

int gamestatus = 0; ///0 == game still on, 1 == game ended

char view[grid][grid];

int game_score = 0, best_score = 0;

size_t game_objects_size;

object_2d *game_objects;

///player model
object_2d *player;

///game variables

size_t bullets_size = 0;

int *bullets_obj;


//stores the player last input
char player_last_input;

void display_view();
void assign_background();
void clean_view();
void render_objects();
void debug_logs();
void game_on();
void player_movement(object_2d *player);
void remove_object(int index_location);
void add_new_object();
int loss_conditions();
void close_game();
void spawn_bullet();
void move_bullet();
void spawn_meteor();
void move_meteor();



void assign_background(){
	for(int i = 0; i < grid; ++i){
		for(int j = 0; j < grid; ++j){
			view[i][j] = '.';
		}
	}
}

void display_view(){
	for(int i = 0; i < grid; ++i){
		for(int j = 0; j < grid; ++j){
			printf("  %c  ",view[i][j]);
		}
		printf("\n\n");
	}
}

void clean_view(){
	system("cls");
}

void render_objects(){
	for(int i = 0; i < game_objects_size; ++i){
		int x = game_objects[i].x, y = game_objects[i].y;
		if((x >= 0 && x <= 9) && (y >= 0 && y <= 9)){
			view[x][y] = game_objects[i].shape;
		}
	}
}

void debug_logs(){
	printf("your score : %d\n",game_score * 47);
	printf("best score : %d\n",best_score);
}

void game_on(){
    spawn_meteor();
    move_bullet();
    move_meteor();
	clean_view();
	assign_background();
	render_objects();
	display_view();
	debug_logs();
}

int loss_conditions(){
    for(int i = 1; i < game_objects_size; ++i){
        if(game_objects[i].is_meteor == 1){
            if(game_objects[i].x == player->x && game_objects[i].y == player->y){
                remove_object(i);
                return 1;
            }
        }
    }

    for(int i = 1; i < game_objects_size; ++i){
        if(game_objects[i].is_bullet == 1){
            for(int j = 0; j < game_objects_size; ++j){
                    if(game_objects[j].is_meteor == 1){
                        if(game_objects[i].x == game_objects[j].x && game_objects[i].y == game_objects[j].y){
                            game_score++;
                            remove_object(i);
                            remove_object(j);
                        }
                    }


            }


        }
    }

	return 0;
}

void close_game(){
	if(game_score * 33 > best_score){
		printf("new score!");
		FILE *temp_fp = fopen("data.txt","w");
		if(temp_fp != NULL){
			fprintf(temp_fp,"gmd:%d",game_score * 33);
			fclose(temp_fp);
		}
		else{
			perror("error");
		}
	}
}


void player_movement(object_2d *player){
    static int temp = 1;
	int getch_input_1 = (int)getch();
	int getch_input_2;

	if(getch_input_1 == 224){
            getch_input_2 = (int)getch();
            switch(getch_input_2){
                case 75: if(player->y != 0) --player->y; break;
                case 77: if(player->y != 9)  ++player->y; break;
            }
	}
	else if(getch_input_1 == 'X'){
            spawn_bullet();
	}

	temp = !temp;

}


void add_new_object(){
	++game_objects_size;
	object_2d *temp_obj = realloc(game_objects,game_objects_size * sizeof(object_2d));
	if(temp_obj == NULL){
        perror("add_new_object_exception");
        exit(1);
	}
	game_objects = temp_obj;
	game_objects[game_objects_size - 1].is_bullet = 0, game_objects[game_objects_size - 1].is_meteor = 0;
	player = &game_objects[0];
}

void remove_object(int index_location){
	for(int i = index_location; i < game_objects_size - 1; ++i){
            game_objects[i] = game_objects[i + 1];
	}
	--game_objects_size;
	object_2d *temp_obj = realloc(game_objects,game_objects_size * sizeof(object_2d));
	if(temp_obj == NULL){
        perror("add_new_object_exception");
        exit(1);
	}
	game_objects = temp_obj;
	player = &game_objects[0];
}


void spawn_bullet(){
    int shape = rand() % 4;
    char shapes[5] = "*!`~";
    add_new_object();
    game_objects[game_objects_size - 1].x = player->x - 1, game_objects[game_objects_size - 1].y = player->y,
     game_objects[game_objects_size - 1].shape = shapes[shape], game_objects[game_objects_size - 1].is_bullet = 1;
}

void move_bullet(){
    for(int i = 1; i < game_objects_size; ++i){
        if(game_objects[i].is_bullet == 1){
            game_objects[i].x--;
            printf("X : %d\n",game_objects[i].x);
            if(game_objects[i].x < 0) remove_object(i);
        }
    }
}

void spawn_meteor(){
    static int temp = 0;
    temp++;
    if(temp == 10){
        srand(time(NULL));
        int shape = rand() % 4, y = rand() % 9;
        char shapes[5] = "XH$Q";
        add_new_object();
        game_objects[game_objects_size - 1].x = 0, game_objects[game_objects_size - 1].y = y,
         game_objects[game_objects_size - 1].shape = shapes[shape], game_objects[game_objects_size - 1].is_meteor = 1;
        temp = 0;
    }
}

void move_meteor(){
    static int temp = 0;
    if(temp == 3){
       for(int i = 1; i < game_objects_size; ++i){
            if(game_objects[i].is_meteor == 1){
                game_objects[i].x++;
            }
        }
        temp = 0;
    }
    temp++;
}

int main(){


    srand(time(NULL));

	game_objects_size = 1;
	game_objects = malloc(game_objects_size * sizeof(object_2d));
	game_objects[0] = (object_2d){'_',9,4,0};

	player = &game_objects[0];


	while(1){
		game_on();
		if(kbhit()) player_movement(player);
		if(loss_conditions()) break;
		Sleep(100);

	}

	free(game_objects);

    printf("you have lost!");


	return 0;

}
