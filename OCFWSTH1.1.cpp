#include<SFML/Graphics.hpp>
#include<windows.h>
#include<stdio.h>
#include <cmath>
#include<time.h>
#include<stdlib.h>
sf::Event event;
sf::RenderWindow window; 

 
const int lx=25,ly=50,stagex=2000,stagey=1000,Lx=15,Ly=12;     //(lx,ly):两个player的碰撞体积；
                                                               //(stagex,stagey):画面大小
															   //(Lx,Ly)子弹大小 
int stage[stagex][stagey];                                         //存放空间占有情况，0为空，1为地板
int ground=200,sta=1,dusty,dusty_=0,dusty__=0,dustP=0;         //ground表示地面y,sta表示游戏状态,0为待机,1为进行中 
                                                               //dusty和dusty_和dusty__分别存储新dx的高度,dustP存储下一步要新生成的dx的位置 


struct bullet{                                                 //子弹类 ,长度Lx，宽度Ly 
	bool team;                                                 //划分发射者，0为a,1为b 
	float x,y,v,vY;                                               //默认v为vX 
	sf::RectangleShape Bullet;
	void make(int X,int Y,bool toward,bool Team){
		x=X;y=Y;team=Team;
		v=toward?lx:-lx;                                        //数值鬼才，子弹速度与人的宽度线性相关 
		Bullet=sf::RectangleShape(sf::Vector2f(Lx,Ly));  
	    Bullet.setFillColor(sf::Color(235,220,155));
		Bullet.setPosition(x,y); 
		vY=0;
    }
	void crash(float X,float Y,bool &bulletlist,int &blood,float &xV,float &v){   //a的子弹则是b的X,Y;    b的子弹则是a的X,Y    ;xV是用来做受击冲力的                                          //b的子弹 
		x+=v; 
		if(v>0&&(stage[(int)x+Lx][(int)y+Ly]==1||stage[(int)x+Lx][(int)y]==1||stage[(int)x+Lx][(int)y+Ly/2]==1)){        //x方向弹跳 
    		x-=v;
			v=-v;
			x+=v;
    		while(stage[(int)x][(int)y+Ly]==1||stage[(int)x][(int)y]==1||stage[(int)x][(int)y+Ly/2]==1)x--;
		}else if(v<0&&(stage[(int)x][(int)y+Ly]==1||stage[(int)x][(int)y]==1||stage[(int)x][(int)y+Ly/2]==1)){
			x-=v;
			v=-v;
			x+=v;
    		while(stage[(int)x+Lx][(int)y+Ly]==1||stage[(int)x+Lx][(int)y]==1||stage[(int)x+Lx][(int)y+Ly/2]==1)x++;
		}
		
    	vY+=1;                                               //重洋建议做子弹抛物线 
    	y+=vY;
    	if(vY>0&&(stage[(int)x+Lx][(int)y+Ly]==1||stage[(int)x][(int)y+Ly]==1||stage[(int)x+Lx/2][(int)y+Ly]==1)){         //嘉禾建议做跳弹 y方向弹跳
    		y-=vY;
			vY=-vY;
			y+=vY;
    		while(stage[(int)x+Lx][(int)y]==1||stage[(int)x+Lx/2][(int)y]==1||stage[(int)x][(int)y]==1)y++;
		}else if(vY<0&&(stage[(int)x+Lx][(int)y]==1||stage[(int)x+Lx/2][(int)y]==1||stage[(int)x][(int)y]==1)){
			y-=vY;
			vY=-vY;
			y+=vY;
    		while(stage[(int)x+Lx][(int)y+Ly]==1||stage[(int)x][(int)y+Ly]==1||stage[(int)x+Lx/2][(int)y+Ly]==1)y--;
		}
    	//if(stage[(int)x+Lx][(int)y+Ly]||v<0&&stage[(int)x][(int)y+Ly]){         
    	//	vY=-vY;
    	//	while(stage[(int)x+Lx][(int)y+Ly])y--;
		//}
		Bullet.setPosition(x,y);
		if(x<=0||x+Lx>=stagex){   //Bullet out! 
			bulletlist=0;
		}
		if(!(x+Lx<X||x>X+lx||y+Ly<Y||y>Y+ly)){                  //撞人 
			blood-=30;
			bulletlist=0;
			xV+=v>0?30:-30;
	    } 
		if(Y+ly<=0){                                           //人掉入悬崖 
			blood=0;
		} 
	} 
}aB[40],bB[40];
struct player{
	bool bulletlist[40];                                       //储存40个子弹是否正在飞行，0为没有飞，1为正在飞 
	float x,y,xV,yV,xA,yA;
	int Blood;
	int jump;                                                //二段跳级数
	int bulletN;
	bool toward;                                             //人的朝向，为0向左，为1向右 
	bool team;
	int timing[10];                                                //各种CD或者sta变量: 0为跳跃的sta(0表示冷却中，1表示待机)
	                                                           //                   1为子弹发射的CD,从50开始到1----0.5s一颗弹 
	                                                           //                   2为a弹夹指针,3为b弹夹指针 
	                                                           //                   4为a是否按下发射检定，5为b是否按下发射检定 ，1=没有按下，0=正在按下 
	sf::RectangleShape body;
	sf::RectangleShape wepon;
	sf::RectangleShape blood;
	void make(int r,int b,int g,int setX,bool Team){
		team=Team;bulletN=6;
		toward=team?0:1;
	    body=sf::RectangleShape(sf::Vector2f(lx,ly));  
	    body.setFillColor(sf::Color(r,b,g));
		x=setX;y=0;//1000-ground-ly;
		xV=0;yV=0;xA=0;yA=0;
	    body.setPosition(x,y);
	    wepon=sf::RectangleShape(sf::Vector2f(Lx,Ly));          //武器的位置大小颜色设置 ,长为(lx+Lx)*0.8,宽为Ly 
	    wepon.setFillColor(sf::Color(0,0,0));
	    wepon.setPosition(x+(toward?lx:-Lx),y+10);
	    for(int i=0;i<10;i++)timing[i]=1;
	    timing[1]=50;
	    timing[2]=0;timing[3]=0; 
	    timing[4]=1;timing[5]=1; 
	    for(int i=0;i<40;i++)bulletlist[i]=0;
	    Blood=900;
	    blood=sf::RectangleShape(sf::Vector2f(team?stagex-Blood:0,0));
	    blood.setFillColor(sf::Color(255,0,0));
    }
    void upBullet(){                                           //上弹 
    	if(timing[1]==0&&bulletN<5){
    		timing[1]=30;
    		bulletN++;
		}else if(timing[1]>0){
			timing[1]--;
		}
	}
	void xMove() {
	    // 每帧重置 xA，防止残留导致自动移动
	    xA = 0;
	    if(team == 0) {                                        //player a
	        if(sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
	            xA = -0.9;
	            toward = 0;
	        }
	        if(sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
	            xA = 0.9;
	            toward = 1;
	        }
	    }
	    else {                                                 //player a
	        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
	            xA = -0.9;
	            toward = 0;
	        }
	        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
	            xA = 0.9;
	            toward = 1;
	        }
	    }
	    // 正确的阻力（速度逐渐减小，而不是反向加速）
	    float friction = -0.08 * xV;
	    xV += xA + friction;
	    // 如果速度非常小，就清零，避免自动漂移
	    if(std::abs(xV) < 0.05) xV = 0;
	    // 更新位置
	    x += xV;
	    if(x < 0 || x > stagex - lx||(stage[(int)x][(int)y]==1||stage[(int)x][(int)y+ly*3/4])||(stage[(int)x+lx][(int)y]==1||stage[(int)x+lx][(int)y+ly*3/4])) x -= xV;                     //注释掉的代码表示是否允许人物从x方向掉出地图 
	    body.setPosition(x, y);
	    wepon.setPosition(x + (toward ? lx : -Lx), y + 10);
	}
    void handleEvent(const sf::Event& event){                           //const表示常量，这里删去暂时无影响；&删去也暂时无影响 
	    if(event.type == sf::Event::KeyPressed){
	        if(team == 0){
	            if(event.key.code == sf::Keyboard::W){
	                if(jump && timing[0]){
	                    jump--;
	                    timing[0] = 0;
	                    yV = -20;
	                }
	            }
	        }else{
	            if(event.key.code == sf::Keyboard::Up){
	                if(jump && timing[0]){
	                    jump--;
	                    timing[0] = 0;
	                    yV = -20;
	                }
	            }
	        }
	    }
	    if(event.type == sf::Event::KeyReleased){
	        if(team == 0 && event.key.code == sf::Keyboard::W)
	            timing[0] = 1;
	
	        if(team == 1 && event.key.code == sf::Keyboard::Up)
	            timing[0] = 1;
	    }
	}
	void yMove() {                                             //包含重力和加速度 速度 位移的更新 
	    if(!(stage[(int)x][(int)y + ly]||stage[(int)x+lx][(int)y+ly]||stage[(int)x+lx/2][(int)y+ly])) {              //grarity 
	        yA = 1;
	    } else {
	        if(yV > 0) yV = 0;
	        yA = 0;
	        jump=2;
	        while(stage[(int)x][(int)y + ly]||stage[(int)x+lx][(int)y+ly]||stage[(int)x+lx/2][(int)y+ly])
	            y--;
	    }
	    yV += yA;
	    y += yV;
	    if(stage[(int)x][(int)y]||stage[(int)x+lx][(int)y]){                         //y方向跳跃撞头 
	    	while(stage[(int)x][(int)y]||stage[(int)x+lx][(int)y]){
	    		y++;
			}
			yV=0;
		}
	    body.setPosition(x, y);
	    wepon.setPosition(x + (toward ? lx : -Lx), y + 10);}
	void shoot(bool team,const sf::Event& event){
		if(team){                                              //b的子弹 
			if(timing[5]&&event.type==sf::Event::KeyPressed&&event.key.code==sf::Keyboard::L&&bulletN>0){  //b子弹成功射出鉴定 
				xV+=toward?-15:15;                                                                         //后坐力 
				timing[5]=0;
				bulletN--;
				bB[timing[3]].make(toward?x+lx+lx:x-lx-Lx,y+10,toward,team);
				bulletlist[timing[3]]=1;
				if(timing[3]==39)timing[3]=0;
				else timing[3]++;	
			}else if(event.type==sf::Event::KeyReleased&&event.key.code==sf::Keyboard::L){
				timing[5]=1;
			}
		}else{                                                 //a的子弹 
			if(timing[4]&&event.type==sf::Event::KeyPressed&&event.key.code==sf::Keyboard::F&&bulletN>0){  //a子弹成功射出鉴定
				xV+=toward?-15:15;
				timing[4]=0;
				bulletN--;
				aB[timing[2]].make(toward?x+lx+lx:x-lx-Lx,y+10,toward,team);
				bulletlist[timing[2]]=1;
				if(timing[2]==39)timing[2]=0;
				else timing[2]++;	
			}else if(event.type==sf::Event::KeyReleased&&event.key.code==sf::Keyboard::F){
				timing[4]=1;
			}
		}
	}
}a,b;

 
int main(){
	sf::Texture t;
	sf::Sprite sky;
	sf::Image i;
	i.loadFromFile("background1.jpg");
	t.loadFromImage(i);
	sky.setTexture(t);
	sky.setPosition(0,0);
	for(int i=0;i<stagex;i++){
		for(int j=0;j<stagey;j++)stage[i][j]=0;
	}
	for(int i=0;i<stagex;i++){
		for(int j=stagey-ground;j<stagey;j++)stage[i][j]=1; 
	}
	
	
	for(int i=800;i<1200;i++){
		for(int j=ground;j<stagey-2*ground;j++)stage[i][j]=1; 
	}
	sf::RectangleShape testwall;testwall=sf::RectangleShape(sf::Vector2f(400,stagey-ground*3));                            //测试墙面 
	testwall.setPosition(800,ground);
	testwall.setFillColor(sf::Color(200,130,30));
	
	dusty=ground;
	sf::RenderWindow window(sf::VideoMode(stagex,stagey),"Oil Car Fighting WSTH");
	sf::RectangleShape earth;earth=sf::RectangleShape(sf::Vector2f(stagex,ground));                            //地面 
	earth.setPosition(0,stagey-ground);
	earth.setFillColor(sf::Color(200,130,30));
	//sf::RectangleShape sky;sky=sf::RectangleShape(sf::Vector2f(stagex,stagey));                            //地面 
	//sky.setPosition(0,0);
	//sky.setFillColor(sf::Color(25,105,255));                          //背景设置 
	
	
	a.make(0,255,50,100,0);
	b.make(255,0,50,1700,1);

	
	while(window.isOpen())                                              //当窗口开着时 
	{                                                                   
		                                                
		while(window.pollEvent(event)){                                  //有没有主动信息进来 
			if(event.type==sf::Event::Closed)window.close();             //调用关闭函数 
            a.shoot(0,event);
		    a.handleEvent(event);
		    b.handleEvent(event);
		    b.shoot(1,event);
		}
		
		window.clear(); 
		window.draw(sky);                                               //背景绘制 
		window.draw(earth);
		window.draw(testwall);
	    
	    
		switch(sta){
			case 1:{
				
				a.xMove();
				a.yMove();
				a.upBullet(); 
				a.blood=sf::RectangleShape(sf::Vector2f(a.Blood,25));
				a.blood.setFillColor(sf::Color(255,0,0));
				a.blood.setPosition(0,50);
				window.draw(a.blood);
				for(int i=0;i<39;i++){
				    if(a.bulletlist[i]){
				        aB[i].crash(b.x,b.y,a.bulletlist[i],b.Blood,b.xV,aB[i].v);
				        window.draw(aB[i].Bullet);
						}
				    } 
				b.xMove();
				b.yMove();
				b.upBullet();
				b.blood=sf::RectangleShape(sf::Vector2f(b.Blood,25));
				b.blood.setFillColor(sf::Color(255,0,0));
				b.blood.setPosition(stagex-b.Blood,50);
				window.draw(b.blood);
				for(int i=0;i<39;i++){
				    if(b.bulletlist[i]){
				        bB[i].crash(a.x,a.y,b.bulletlist[i],a.Blood,a.xV,bB[i].v);
				        window.draw(bB[i].Bullet);
				        }
				    } 
        	    }
        	    
        	    
				
		        window.draw(a.body);
                window.draw(a.wepon);
                window.draw(b.body);
                window.draw(b.wepon);
				break;
		}; 
		window.display();
		Sleep(10);
	}
}







/*void by(){
	
	sf::Texture t;
	sf::Sprite s;
	sf::Image i;
	i.loadFromFile("ugly.png");
	t.loadFromImage(i);
	s.setTexture(t);
	
	
	sf::CircleShape shape(50.f);                                     //半径
	shape.setFillColor(sf::Color::Blue);                               //Blue可以用（r,g,b）代替 

	i.createMaskFromColor(sf::Color(255,255,255));                          //设置（255，255，255）颜色为透明色 
	s.setPosition(x,y);                                                  // 设置图像放置位置 
	s.setScale(lx,ly);                                                     //图像放大(0.2,0.2)倍 

    I.loadFromFile("son.png");
    T.loadFromImage(I);
    S.setTexture(T); 
   S.setPosition(700-x,y);
    S.setScale(lx,ly);
    
//    i1.loadFromFile("hoto.png");
//    t1.loadFromImage(i1);
//    s1.setTexture(t1);
//    s1.setPosition(0,50);
//    s1.setScale(0.5,0.5);
    
//	while(window.isOpen())                                              //当窗口开着时 
//	{                                                                   
//		sf::Event event;                                                
//		while(window.pollEvent(event)){                                  //有没有主动信息进来 
//			if(event.type==sf::Event::Closed)window.close();             //调用关闭函数 
//		}
//		window.clear();                                                //清空 
//	
//		
//		window.display();                                                   //显示画的内容 
//
//		Sleep(1);
//	}

//}*/


