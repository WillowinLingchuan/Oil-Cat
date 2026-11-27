#include<SFML/Graphics.hpp>
#include<windows.h>
#include<stdio.h>
#include <cmath>
#include<time.h>
#include<stdlib.h>
sf::Event event;
sf::RenderWindow window; 

 
const int lx=20,ly=40,stagex=2000,stagey=1000,Lx=10,Ly=8,yedge=100,yhigh=1000,ylow=700;                 //(lx,ly):两个player的碰撞体积；
                                                               //(stagex,stagey):画面大小
															   //(Lx,Ly)子弹大小 
int stage[stagex][stagey];                                         //存放空间占有情况，0为空，1为地板
int ground=200,sta=1,dusty,dusty_=0,dusty__=0,dustP=0;         //ground表示地面y,sta表示游戏状态,0为待机,1为进行中 
                                                               //dusty和dusty_和dusty__分别存储新dx的高度,dustP存储下一步要新生成的dx的位置 
struct earth{
	int high,x,r,g,b;                                                  //dx的高度和当前所在的横坐标 
	sf::RectangleShape dust;
	make(int setHigh,int xposition,int r,int g,int b){
		high=setHigh;
		dust=sf::RectangleShape(sf::Vector2f(1,high));
		x=xposition;
		dust.setFillColor(sf::Color(r,g,b));
		dust.setPosition(x,stagey-high);
	}
}dustlist[stagex];
int cony(int &y,int &y_,int &y__){
	srand(time(0));
	if(y>yhigh){
		y__=-rand()%5;
	}else if(y<yhigh&&y>ylow){
		y__=rand()%5*(y__%2?-1:1);
	}else{
		y__=rand()%5;
	}
	y_+=y__;
	y+=y_;
	if(y<yedge){
		return 0;
	}else{
		return y;
	}
}

void dustturn(){ 
	if(dustP==stagex-1){                                        //指针移动 
		dustP=0;
	}else{
		dustP++;
	}
	for(int i=0;i<stagex;i++){                                  //所有地面平移 ，重设所有x 
		if(dustlist[i].x==0){                                   //左边消失 
			dustlist[i].x=stagex-1;
		}else{
			dustlist[i].x--;                                    //画画需要加入主函数 
		}
		dustlist[i].dust.setPosition(dustlist[i].x,stagey-dustlist[i].high);
		for(int j=0;j<stagey;j++){
			stage[dustlist[i].x][j]=0;
		}
		for(int j=dustlist[i].high;j>=0;j--){
			stage[dustlist[i].x][j]=1;
		}
	}
	dustlist[dustP].high=cony(dusty,dusty_,dusty__);
	dustlist[dustP].make(dustlist[dustP].high,dustlist[dustP].x,dustlist[dustP].r,dustlist[dustP].g,dustlist[dustP].b);
}
 
int main(){
	for(int i=0;i<stagex;i++){
		for(int j=0;j<stagey;j++)stage[i][j]=0;
	}
	for(int i=0;i<stagex;i++){
		for(int j=stagey-ground;j<stagey;j++)stage[i][j]=1; 
	}
	dusty=ground;
	sf::RenderWindow window(sf::VideoMode(stagex,stagey),"Oil Car Fighting WSTH");
	sf::RectangleShape sky;sky=sf::RectangleShape(sf::Vector2f(stagex,stagey));                            //地面 
	for(int i=0;i<stagex;i++){
		dustlist[i].make(200,i,0,0,0);///////////////////////////////////////////////////////////
	}
	dustP=stagex-1;
	
	while(window.isOpen())                                              //当窗口开着时 
	{                                                                   
		                                                
		while(window.pollEvent(event)){                                  //有没有主动信息进来 
			if(event.type==sf::Event::Closed)window.close();             //调用关闭函数  
		}
		
		window.clear(); 
                                            //背景绘制 

		switch(sta){
			case 1:{
				dustturn();
				for(int i=0;i<stagex;i++){
					window.draw(dustlist[i].dust);
				}
				break;
		}; 
		window.display();
		Sleep(10);
	}
}
}

