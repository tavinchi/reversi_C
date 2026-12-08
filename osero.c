#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define none  0
#define white 1
#define black 2

int key;
int target[10][10];
int target_x;
int target_y;
int num;
int cnt_pass;	//pass2連続ならゲーム終了
int flip_cnt[8]={0}; //→、←、↑、↓、↗、↘、↖、↙

void drawMAP(){
	system("cls");
	if(num%2==0){
		printf("黒の番\n");
	}else{
		printf("白の番\n");
	}
	for(int i=1;i<9;i++){
		for(int j=1;j<9;j++){
			if(target_x==j && target_y==i){
				printf("◎ ");
			}else if(target[i][j]==white){
				printf("● ");
			}else if(target[i][j]==black){
				printf("○ ");
			}else if((target[i][j]==none) && !((j==target_x)&&(i==target_y)) ){
				printf(". "); //空きかつ選択外なら
			}else{

			}
		}
		printf("\n");
	}
}
void init(){
	target[4][4]=white;
	target[4][5]=black;
	target[5][4]=black;
	target[5][5]=white;
	target_x=1;
	target_y=1;
	drawMAP();
}
void input(){
	key = _getch();
}
int check_empty(){
	if(target[target_y][target_x]!=none){
		return 0;
	}else{
		return 1;
	}
}

int check_right(int x,int y){
	//右方向
	int my_color = (num%2==0)?black:white;
	int enemy_color = (num%2==0)?white:black;

	if(target[y][x+1]!=enemy_color) return 0;

	for(int i= 1;x+i<10;i++){ 
		if(target[y][x+i]==my_color){
			return i-1;
		}else if(target[y][x+i]==none){
			return 0;
		}
	}

	return 0;
}

int check_left(int x,int y){
	//左方向
	int my_color = (num%2==0)?black:white;
	int enemy_color = (num%2==0)?white:black;

	if(target[y][x-1]!=enemy_color) return 0;

	for(int i= 1;x-i>=0;i++){
		if(target[y][x-i]==my_color){
			return i-1;
		}else if(target[y][x-i]==none){
			return 0;
		}
	}
	return 0;
}

int check_top(int x,int y){
	//上方向
	int my_color = (num%2==0)?black:white;
	int enemy_color = (num%2==0)?white:black;

	if(target[y-1][x]!=enemy_color) return 0;

	for(int i=1;y-i>=0;i++){
		if(target[y-i][x]==my_color){
			return i-1;
		}else if(target[y-i][x]==none){
			return 0;
		}
	}
	return 0;
}

int check_down(int x,int y){
	//下方向
	int my_color = (num%2==0)?black:white;
	int enemy_color = (num%2==0)?white:black;

	if(target[y+1][x]!=enemy_color) return 0;

	for(int i=1;i+y<10;i++){
		if(target[y+i][x]==my_color){
			return i-1;
		}else if(target[y+i][x]==none){
			return 0;
		}
	}
	return 0;
}

int check_RT(int x,int y){
	//右上ななめ方向
	int my_color = (num%2==0)?black:white;
	int enemy_color = (num%2==0)?white:black;

	if(target[y-1][x+1]!=enemy_color) return 0;

	for(int i=1;y-i>=0 && x+i<10;i++){
		if(target[y-i][x+i]==my_color){
			return i-1;
		}else if(target[y-i][x+i]==none){
			return 0;
		}
	}
	return 0;
}

int check_RD(int x,int y){
	//右下ななめ方向
	int my_color = (num%2==0)?black:white;
	int enemy_color = (num%2==0)?white:black;

	if(target[y+1][x+1]!=enemy_color) return 0;

	for(int i=1;y+i<10 && x+i<10;i++){
		if(target[y+i][x+i]==my_color){
			return i-1;
		}else if(target[y+i][x+i]==none){
			return 0;
		}
	}
	return 0;
}

int check_LT(int x,int y){
	//左上ななめ方向
	int my_color = (num%2==0)?black:white;
	int enemy_color = (num%2==0)?white:black;

	if(target[y-1][x-1]!=enemy_color) return 0;

	for(int i=1;y-i>=0 && x-i>=0;i++){
		if(target[y-i][x-i]==my_color){
			return i-1;
		}else if(target[y-i][x-i]==none){
			return 0;
		}
	}
	return 0;
}

int check_LD(int x,int y){
	//左下ななめ方向
	int my_color = (num%2==0)?black:white;
	int enemy_color = (num%2==0)?white:black;

	if(target[y+1][x-1]!=enemy_color) return 0;

	for(int i=1;y+i<10 && x-i>=0;i++){
		if(target[y+i][x-i]==my_color){
			return i-1;
		}else if(target[y+i][x-i]==none){
			return 0;
		}
	}
	return 0;
}

int check_put(){
	int flg=0;	
	flip_cnt[0]=check_right(target_x,target_y);	//右方向  
	flip_cnt[1]=check_left(target_x,target_y);	//左方向
	flip_cnt[2]=check_top(target_x,target_y);	//上方向
	flip_cnt[3]=check_down(target_x,target_y);	//下方向
	flip_cnt[4]=check_RT(target_x,target_y);	//右上ななめ
	flip_cnt[5]=check_RD(target_x,target_y);	//右下ななめ
	flip_cnt[6]=check_LT(target_x,target_y);	//左上ななめ
	flip_cnt[7]=check_LD(target_x,target_y);	//左下ななめ

	for(int i=0;i<8;i++){
		if(flip_cnt[i]){
			return 1;
		}
	}
	return 0;
}

void reverse_right(int cnt,int x, int y){
	int my_color=(num%2==0)? black:white;

	for(int i=0;i<=cnt;i++){
		target[y][x+i]=my_color;
	}
}

void reverse_left(int cnt,int x, int y){
	int my_color=(num%2==0)? black:white;

	for(int i=0;i<=cnt;i++){
		target[y][x-i]=my_color;
	}
}

void reverse_top(int cnt,int x, int y){
	int my_color=(num%2==0)? black:white;

	for(int i=0;i<=cnt;i++){
		target[y-i][x]=my_color;
	}
}

void reverse_down(int cnt,int x, int y){
	int my_color=(num%2==0)? black:white;

	for(int i=0;i<=cnt;i++){
		target[y+i][x]=my_color;
	}
}

void reverse_RT(int cnt,int x, int y){
	int my_color=(num%2==0)? black:white;

	for(int i=0;i<=cnt;i++){
		target[y-i][x+i]=my_color;
	}
}

void reverse_RD(int cnt,int x, int y){
	int my_color=(num%2==0)? black:white;

	for(int i=0;i<=cnt;i++){
		target[y+i][x+i]=my_color;
	}
}

void reverse_LT(int cnt,int x, int y){
	int my_color=(num%2==0)? black:white;

	for(int i=0;i<=cnt;i++){
		target[y-i][x-i]=my_color;
	}
}

void reverse_LD(int cnt,int x, int y){
	int my_color=(num%2==0)? black:white;

	for(int i=0;i<=cnt;i++){
		target[y+i][x-i]=my_color;
	}
}

void reverse(){
	reverse_right(flip_cnt[0],target_x,target_y);
	reverse_left(flip_cnt[1], target_x,target_y);
	reverse_top(flip_cnt[2],target_x,target_y);
	reverse_down(flip_cnt[3],target_x,target_y);
	reverse_RT(flip_cnt[4],target_x,target_y);
	reverse_RD(flip_cnt[5],target_x,target_y);
	reverse_LT(flip_cnt[6],target_x,target_y);
	reverse_LD(flip_cnt[7],target_x,target_y);

}

int check(){
	if(check_empty()!=1){
		//空マスか?
		printf("空きではない\n");
		return 0;
	}
	if(check_put()!=1){
		//置けるか?
		printf("置けないよ1\n");
		return 0;
	}else{
		reverse();
		num++;
		return 1;
	}


}
void controll(){
	if(key== 0|| key== 224){
		key = _getch();
		if(key == 77){
			if(target_x != 8){
				target_x++;
			}
		}else if(key==72){
			if(target_y != 1){
				target_y--;
			}
		}else if(key==80){
			if(target_y != 8){
				target_y++;
			}
		}else if(key==75){
			if(target_x != 1){
				target_x--;
			}
		}
	}else{
		if(key==27){
			//ESC
			printf("終了します\n");
			exit(0);		
		}else if(key ==13){
			//ENTER
			if(check()){
				//成功音
				Beep(1000,200);
			}else{
				//失敗音
				Beep(300,200);
			}
			
		}
	}
}
void output(){
	drawMAP();
}

void check_pass(){
	int cnt_black=0;
	int cnt_white=0;
	for(int i=1;i<9;i++){
		for(int j=1;j<9;j++){

			if(target[i][j]!=none) continue;

			if(check_right(j,i)){
				cnt_pass=0;
				return;
			}
			if(check_left(j,i)){
				cnt_pass=0;
				return;
			}
			if(check_top(j,i)){
				cnt_pass=0;
				return;
			}
			if(check_down(j,i)){
				cnt_pass=0;
				return;
			}
			if(check_RT(j,i)){
				cnt_pass=0;
				return;
			}
			if(check_RD(j,i)){
				cnt_pass=0;
				return;
			}
			if(check_LT(j,i)){
				cnt_pass=0;
				return;
			}
			if(check_LD(j,i)){
				cnt_pass=0;
				return;
			}
		}
	}
	cnt_pass++;

	if(cnt_pass==2){
		printf("両方置けません、終了!\n");
		for(int i=1;i<9;i++){
			for(int j=1;j<9;j++){
				if(target[i][j]==black){
					cnt_black++;
				}else if(target[i][j]==white){
					cnt_white++;
				}
			}
		}
		if(cnt_black>cnt_white){
			printf("黒の勝ち!\n");
		}else if(cnt_black==cnt_white){
			printf("引き分け!\n");
		}else{
			printf("白の勝ち!\n");
		}
		exit(0);
	}else if(cnt_pass==1){
		num++;
		printf("パス!!!\n");
		drawMAP();
	}
	return;
}

int main(){
	init();
	while(1){
		check_pass();
		input();
		controll();
		output();	
	}
	return 0;
}