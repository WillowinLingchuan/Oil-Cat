#include<SFML/Graphics.hpp>
#include<windows.h>
#include<stdio.h>
#include <cmath>
#include<time.h>
#include<ctime>
#include<stdlib.h>
#include<SFML/Audio.hpp>
#include<fstream>
#include<iostream>

const int lx=25,ly=50,stagex=2000,stagey=1000,Lx=15,Ly=12;//两个player的碰撞体积,子弹的体积 
int stage[stagex][stagey];//用于判断所处位置状态，适用于角色移动 /存放空间占有情况，0为空，1为地板和墙面，4为浮板 ，3为地刺，2为移动浮板 ，5为最高的浮板 
                          //6为左下角墙角，子弹穿人不穿 
int sta2=0;                                                 //帮助场景切换（团队介绍） 
int ground=200,sta=0,dusty,dusty_=0,dusty__=0,dustP=0;      //sta表示状态0：待机1：游戏2,3：团队介绍 //ground表示地面 //dusty和dusty_和dusty__分别存储新dx的高度,dustP存储下一步要新生成的dx的位置 
                                               //划分发射者 
//int timeAll[1000];
struct Teamers{
    sf::Texture t;
    sf::Sprite sky;
    sf::Image i;
    int x,y;
    sf::Texture t2;
    sf::Sprite sky2;
    sf::Image i2;
     sf::Texture t3;
    sf::Sprite sky3;
    sf::Image i3;
    bool random;
    int randX, randY;

    void make1(){//团队介绍界面
        i.loadFromFile("teamers3.jpg");
        t.loadFromImage(i);
        sky.setTexture(t);
        float scaleX = 2000.0f / t.getSize().x;   
        float scaleY = 1020.0f / t.getSize().y;   
        sky.setScale(scaleX, scaleY); 
        x=0;y=-20;
        sky.setPosition(x,y);
        i2.loadFromFile("teamer1.jpg");
        t2.loadFromImage(i2);
        sky2.setTexture(t2);
        i3.loadFromFile("teamer2.jpg");
        t3.loadFromImage(i3);
        sky3.setTexture(t3);
        float scaleX2 = 1000.0f / t2.getSize().x;
        float scaleY2 = 1000.0f / t2.getSize().y;
         float scaleX3 = 1000.0f / t3.getSize().x;
        float scaleY3= 1000.0f / t3.getSize().y;
        sky2.setScale(scaleX2, scaleY2);
        sky2.setPosition(0,0);
        sky3.setScale(scaleX3, scaleY3);
        sky3.setPosition(1000,0);
    }
}teamers;


struct Waiting{
  	//待机界面 以及结束界面 
	sf::Font font;//文字 
	sf::Text text1;
	sf::Text text2;
	sf::Text text3;
	sf::Text text4;
	sf::Text text5;
	sf::Text end;
	sf::Text end1;
	float time1=0.0f;
	float lim=0.5f;//使得文字闪烁的极限时间 
	void write(){
		bool loaded = font.loadFromFile("C:\\Windows\\Fonts\\arial.ttf");//调用文字使用（不过仅能英文，中文还会导致乱码）
		end.setFont(font);
		end.setCharacterSize(200);
		end.setFillColor(sf::Color::White);
		end.setOutlineColor(sf::Color::Red);
		end.setOutlineThickness(5);
		end.setString("Game over");
		end.setPosition(stagex*6/20,stagey*2/9); 
		end1.setFont(font);
		end1.setCharacterSize(80);
		end1.setFillColor(sf::Color::Black);
		end1.setOutlineColor(sf::Color::White);
		end1.setOutlineThickness(5);
		end1.setString("Click any way to come back");
		end1.setPosition(stagex*3/10,stagey*5/9); 
		text5.setFont(font);
		text5.setCharacterSize(50);
		text5.setFillColor(sf::Color::Red);
		text5.setOutlineColor(sf::Color::Yellow);
		text5.setOutlineThickness(2);
		text5.setString("teamers");
		text5.setPosition(stagex*9/20,stagey*4/5);//同样中间位置（手动调试） 
		text4.setFont(font);//文字 
		text4.setCharacterSize(40);
		text4.setFillColor(sf::Color::White);
		text4.setOutlineColor(sf::Color::Black);
		text4.setOutlineThickness(2);
		text4.setString("S(save)");
		text4.setPosition(10,60);//同样中间位置（手动调试） 
		text3.setFont(font);
		text3.setCharacterSize(50);
		text3.setFillColor(sf::Color::Red);
		text3.setOutlineColor(sf::Color::Yellow);
		text3.setOutlineThickness(2);
		text3.setString(" L(load)");
		text3.setPosition(10,stagey*5/6);
        text2.setFont(font);//文字 
		text2.setCharacterSize(59);
		text2.setFillColor(sf::Color::White);
		text2.setOutlineColor(sf::Color::Black);
		text2.setOutlineThickness(2);
		text2.setString("Introduction");
		text2.setPosition(stagex*8/19,stagey*2/3);//同样中间位置（手动调试） 
		text1.setFont(font);
		text1.setCharacterSize(50);
		text1.setFillColor(sf::Color::Red);
		text1.setOutlineColor(sf::Color::Yellow);
		text1.setOutlineThickness(2);
		text1.setString("Click Anyway To Start");
		sf::FloatRect textBounds=text1.getLocalBounds();//获取位置x,y,width,height 
		text1.setOrigin(textBounds.width/2.0f,textBounds.height/2.0f);//强制居中 
		text1.setPosition(stagex/2,stagey/2+50);}
		void update(float s){                          //更新时间状态控制闪烁 
			time1+=s;
			if(time1>=lim){
				time1=0.0f;
				sf::Color currentColor=text1.getFillColor();
				currentColor.a=(currentColor.a==255)?0:255;
				text1.setFillColor(currentColor);
				sf::Color outlineColor=text1.getOutlineColor();
				outlineColor.a=(outlineColor.a==255)?0:255;
				text1.setOutlineColor(outlineColor);
				sf::Color currentColor1=end1.getFillColor();
				currentColor1.a=(currentColor1.a==255)?0:255;
				end1.setFillColor(currentColor1);
				sf::Color outlineColor1=end1.getOutlineColor();
				outlineColor1.a=(outlineColor1.a==255)?0:255;
				end1.setOutlineColor(outlineColor1);
				
			}
		}
	void draw(sf::RenderWindow& window){
		window.draw(text1);
		window.draw(text2);
		window.draw(text3);
		window.draw(text5);
	}
	bool isText2Clicked(const sf::Vector2i& mousePos, const sf::RenderWindow& window){//设计新函数判断text2的位置 ）
		sf::Vector2f mouseWorldPos = window.mapPixelToCoords(mousePos);
		sf::FloatRect area2= text2.getGlobalBounds();//text2的矩形位置 
		return area2.contains(mouseWorldPos);//判断鼠标位置是否在text2的矩形范围内（是sf::floatRect的核心函数之一）bool型返回true或者false 
	}
	bool isText5Clicked(const sf::Vector2i& mousePos, const sf::RenderWindow& window){//设计新函数判断text5的位置 ）
		sf::Vector2f mouseWorldPos = window.mapPixelToCoords(mousePos);
		sf::FloatRect area5= text5.getGlobalBounds();//text2的矩形位置 
		return area5.contains(mouseWorldPos);//判断鼠标位置是否在text2的矩形范围内（是sf::floatRect的核心函数之一）bool型返回true或者false 
	}
}waiting;

struct BKG{
	sf::Texture t;//背景图 
	sf::Sprite sky;
	sf::Image i;
	sf::Texture T;//团队介绍背景图 
	sf::Sprite Sky;
	sf::Image I;
	sf::Texture t2;//云 
	sf::Sprite sky2;
	sf::Image i2;
	sf::Texture t3;//云朵 
	sf::Sprite sky3;
	sf::Image i3;
	sf::Texture t4;//云朵 
	sf::Sprite sky4;
	sf::Image i4;
	sf::Texture t5;  //地上的草 
	sf::Sprite sky5;
	sf::Image i5;
	sf::Texture t6;//
	sf::Sprite sky6;
	sf::Image i6;
	sf::Texture t0;//
	sf::Sprite sky0;
	sf::Image i0;
	sf::Texture t7;//悬崖 
	sf::Sprite sky7;
	sf::Image i7;
	sf::Texture t8;//背景图 
	sf::Sprite sky8;
	sf::Image i8;
	sf::Texture t9;//地板 
	sf::Sprite sky9;
	sf::Image i9;
	sf::Texture t10;//地板 
	sf::Sprite sky10;
	sf::Image i10;
	sf::Texture t11;//地板 
	sf::Sprite sky11;
	sf::Image i11;
	int x,y;int x2,y2;
	sf::Texture t12;//背景图 
	sf::Sprite sky12;
	sf::Image i12;
	sf::Texture t13;//背景图 
	sf::Sprite sky13;
	sf::Image i13;
	sf::Texture t14;
	sf::Sprite sky14;
	sf::Image i14;
	float dx,dy;
	void make(){
		dx=0;dy=0;
		i.loadFromFile("background1.jpg");//游戏背景板 
    	t.loadFromImage(i);
    	sky.setTexture(t);
    	I.loadFromFile("background.jpg");//团队介绍背景板 
    	T.loadFromImage(I);
    	Sky.setTexture(T);
    	i2.loadFromFile("cloud.jpg");//中间的云 
		i2.createMaskFromColor(sf::Color(255,255,255));
    	t2.loadFromImage(i2);
    	sky2.setTexture(t2);
    	i3.loadFromFile("cloud2.jpg");	//左上云 
		i3.createMaskFromColor(sf::Color(255,255,255));
    	t3.loadFromImage(i3);
    	sky3.setTexture(t3);
    	i4.loadFromFile("cloud4.jpg");//左中云 
		i4.createMaskFromColor(sf::Color(255,255,255));
    	t4.loadFromImage(i4);
    	sky4.setTexture(t4);
    	i5.loadFromFile("wrap.jpg");//草丛陷阱 
		i5.createMaskFromColor(sf::Color(255,255,255));
    	t5.loadFromImage(i5);
    	sky5.setTexture(t5);
    	i6.loadFromFile("tree.jpg");//树桩 
		i6.createMaskFromColor(sf::Color(255,255,255));
    	t6.loadFromImage(i6);
    	sky6.setTexture(t6);
    	i0.loadFromFile("background0.jpg");//初始背景板 
    	t0.loadFromImage(i0);
    	sky0.setTexture(t0);
    	i7.loadFromFile("cliff1.jpg");
		i7.createMaskFromColor(sf::Color(255,255,255));
    	t7.loadFromImage(i7);
    	sky7.setTexture(t7);
    	i8.loadFromFile("cliff2.jpg");//右边悬崖 
		i8.createMaskFromColor(sf::Color(255,255,255));
    	t8.loadFromImage(i8);
    	sky8.setTexture(t8);
    	i9.loadFromFile("dress.jpg");//地板 
		i9.createMaskFromColor(sf::Color(255,255,255));
    	t9.loadFromImage(i9);
    	sky9.setTexture(t9);
    	i10.loadFromFile("cliff3.jpg");//左边悬崖 
    	t10.loadFromImage(i10);
    	sky10.setTexture(t10);
    	i11.loadFromFile("cloud3.jpg");//左下 
		i11.createMaskFromColor(sf::Color(255,255,255));
    	t11.loadFromImage(i11);
    	sky11.setTexture(t11);
    	i12.loadFromFile("board1.jpg");//右中 
		i12.createMaskFromColor(sf::Color(255,255,255));
    	t12.loadFromImage(i12);
    	sky12.setTexture(t12);
    	i13.loadFromFile("board2.jpg");//右上 
		i13.createMaskFromColor(sf::Color(255,255,255));
    	t13.loadFromImage(i13);
    	sky13.setTexture(t13);
        i14.loadFromFile("tree2.jpg");//树木 
        i14.createMaskFromColor(sf::Color(255,255,255));
    	t14.loadFromImage(i14);
    	sky14.setTexture(t14);
    
    	float scaleX14 = 200.0 / t14.getSize().x;   
        float scaleY14 = 470.0 / t14.getSize().y; 
    	float scaleX13 = 240.0 / t13.getSize().x;   
        float scaleY13 = 170.0 / t13.getSize().y; 
    	float scaleX12 = 330.0 / t12.getSize().x;   
        float scaleY12 = 158.0 / t12.getSize().y; 
    	float scaleX11 = 200.0 / t11.getSize().x;   
        float scaleY11 = 98.0 / t11.getSize().y; 
    	float scaleX = 300.0 / t2.getSize().x;   
        float scaleY = 130.0 / t2.getSize().y; 
        float scaleX0 = 2000.0 / t0.getSize().x;   
        float scaleY0 = 1000.0/ t0.getSize().y; 
        float scaleX7 = 110.0 / t7.getSize().x;   
        float scaleY7 = 490.0 / t7.getSize().y; 
        float scaleX8= 250.0 / t8.getSize().x;   
        float scaleY8 = 600.0 / t8.getSize().y; 
        float scaleX9 = 2000.0/ t9.getSize().x;   
        float scaleY9 = 250.0 / t9.getSize().y; 
        float scaleX3= 250.0 / t3.getSize().x;   
        float scaleY3= 80.0 / t3.getSize().y; 
        float scaleX4= 40.0 / t4.getSize().x;   
        float scaleY4= 8.0 / t4.getSize().y; 
        float scaleX5= 790.0 / t5.getSize().x;   
        float scaleY5 = 85.0 / t5.getSize().y; 
        float scaleX6= 333.0 / t6.getSize().x;   
        float scaleY6 = 230.0 / t6.getSize().y; 
        float scaleX10 = 50.0 / t10.getSize().x;   
        float scaleY10 = 65.0 / t10.getSize().y; 
    	x=0;y=0;
    	sky.setPosition(x,y);
    	Sky.setPosition(x-30,y-160);
    	sky0.setPosition(x,y);
    	sky2.setPosition(845,140);
    	sky3.setPosition(460,260);
    	sky4.setPosition(118,410);
    	sky5.setPosition(110,830); 
		sky6.setPosition(850,710);  
		sky7.setPosition(0,280);
		sky8.setPosition(1850,300);
		sky9.setPosition(0,770); 
		sky10.setPosition(50,795);
		sky11.setPosition(570,545);
		sky12.setPosition(1235,510);
		sky13.setPosition(1665,375);
		sky14.setPosition(1780,450);
			
    	sky2.setScale(scaleX,scaleY);
    	sky3.setScale(scaleX3,scaleY3);
    	sky4.setScale(scaleX,scaleY);
    	sky5.setScale(scaleX5,scaleY5);
    	sky6.setScale(scaleX6,scaleY6);
    	sky0.setScale(scaleX0,scaleY0);
    	sky7.setScale(scaleX7,scaleY7);
    	sky8.setScale(scaleX8,scaleY8);
    	sky9.setScale(scaleX9,scaleY9);
    	sky10.setScale(scaleX10,scaleY10);
    	sky11.setScale(scaleX11,scaleY11);
    	sky12.setScale(scaleX12,scaleY12);
    	sky13.setScale(scaleX13,scaleY13);
    	sky14.setScale(scaleX14,scaleY14);
    	
	}
	void con(float x1,float y1,float x2,float y2,int *X,int *Y,int&t){//使得背景板随人物相对移动 
	    //背景坐标 ，有效背景大小为（2275，1170）,所以0<=X<=275,0<=Y<=170 
		float l=(x1-x2)*(x1-x2)+(y1-y2)*(y1-y2);
	    float k=(l/40)/((stagex)*(stagex)+(stagey)*(stagey));
		*X=275*(-(x1+x2+lx)/(stagex*2));
	    *Y=170*((y1+y2+ly*2)/(stagey*2)/4-1);
	    sky.setPosition(x,y);
	    sky.setScale(1-k*2,1-k);
	    
	    t+=2;
	    t%=360;
		dy=10*std::sin(t*3.14/180);
		sky2.setPosition(845+dx,140+dy);
    	sky3.setPosition(460+dx,260+dy);
    	sky4.setPosition(118+dx,410+dy);
		sky7.setPosition(0,280);
		sky11.setPosition(570+dx,545+dy);
		sky12.setPosition(1235+dx,510+dy);
		sky13.setPosition(1665+dx,375+dy);
    }
}back;
struct FloatBoard {
    sf::RectangleShape shape;  
    sf::Texture t15;//贴图 
	sf::Sprite sky15;
	sf::Image i15;
    float x, y;                
    float speed;              
    int dir;
	int  isOnFloatBoard(float x0,float y0) {                    //判断人物是否在浮动浮板上 
    // 计算脚底Y坐标,豆包提醒脚底+1像素 
        int footY = (int)(y0 + ly + 1);
    
        int leftX = (int)x0;          // 左
        int midX = (int)(x0 + lx / 2); // 中
        int rightX = (int)(x0 + lx);  // 右
        return (stage[leftX][footY] == 2) || 
               (stage[midX][footY] == 2) || //三合一 
               (stage[rightX][footY] == 2);
    }                  
    void init() {
        shape.setSize(sf::Vector2f(200, 5));
        shape.setFillColor(sf::Color(0,0,0,80)) ;
        i15.loadFromFile("bridge.jpg");//贴图 
        i15.createMaskFromColor(sf::Color(255,255,255));
    	t15.loadFromImage(i15);
    	sky15.setTexture(t15);
    	float scaleX15 = 290.0 / t15.getSize().x;   
        float scaleY15 = 200.0 / t15.getSize().y; 
        sky15.setScale(scaleX15,scaleY15);
        x = 100.0f;
        y = 300.0f;
        shape.setPosition(x, y);
        sky15.setPosition(x-45,230);
        speed = 100.0f;        // 移动速度（可调整）
        dir = 1;  
    }

                           // 更新浮板位置（核心：随时间移动）
    void update(float dt,sf::RenderWindow&window,float &x0,float y0,float &x1,float y1,bool aonboard,bool bonboard) {                // 计算位移（dt保证不同帧率速度一致）,后面引入了s 
        for(int i=(int)x; i<x+200; i++){
    		for(int j=(int)y; j<y+40; j++){
    			if(i>=0 && i<stagex && j>=0 && j<stagey) stage[i][j] = 0;
    		}
    	}
		x += speed * dir * dt;
		if(aonboard) x0+=speed * dir * dt;
		if(bonboard){ 
		x1+=speed * dir * dt;}
		
        
        if (x <= stagex/2) { // 边界检测：100（左） ~ 1900-200（右，避免浮板超出1900）
            x = stagex/2;
            dir = 1;  // 转向右
        } else if (x >= 1700.0f) {
            x = 1700.0f;
            dir = -1; // 转向左
        }
        shape.setPosition(x, y);
		sky15.setPosition(x-45,180); //  同步图形位置
        window.draw(shape);
        
        for(int i=(int)x; i<x+200; i++){
    		for(int j=(int)y; j<y+40; j++){
    			if(i>=0 && i<stagex && j>=0 && j<stagey) stage[i][j] = 2; // 浮板区域stage设为2
		
    		}
    	}
    }                     
}board;

struct boom{
	sf::CircleShape fire;                           //用圆模拟爆炸 
	int r,                                      //爆炸阶段,兼半径,兼透明度 
	x,y,g;
	bool team; 
	void make(int X,int Y,int TEAM){
		x=X;
		y=Y;
		r=0;
		g=0;
		team=TEAM; 
		fire.setRadius(r);
		fire.setFillColor(sf::Color(255,g,0,255-r));                  //在0.255秒中使爆炸结束 
		fire.setPosition(x-r,y-r);
	}
	void develope(sf::RenderWindow &window,int &blood,float&xV,float X,float Y,int pf){
		int x1=X+lx/2,y1=Y+ly/2;
		if(r<150)r+=6;
		else if(r<200)r+=5;
		else if(r<255)r+=3; 
		if(r>=255)r=-1;
		g++;
		fire.setRadius(r);
		fire.setPosition(x-r,y-r);
		fire.setFillColor(sf::Color(255,g,0,255-r));
		window.draw(fire);
		if(((x-x1)*(x-x1)+(y-y1)*(y-y1))<r*r&&pf!=0){
			blood-=2;
			if(x1<x){
				xV-=(255-r)/100;
			}else{
				xV+=(255-r)/100;
			}
		} 
	}
}aF[30],bF[30]; 

struct bullet{
	bool team;   
	int fall;                                                                                                                                          
	float x,y,v,vY,Ymax;				 //子弹类 ,长度Lx，宽度Ly    
	sf::RectangleShape Bullet;//划分发射者，0为a,1为b 
	sf::SoundBuffer leg;
	sf::Sound sgun_Up;
	void make(int X,int Y,bool toward,bool Team,int Fall){
		leg.loadFromFile("Jump.ogg");
		sgun_Up.setBuffer(leg);
        sgun_Up.setVolume(10); 
        sgun_Up.setLoop(false); 

		fall=Fall;
		if(fall==1){
			x=X;y=Y;team=Team;Ymax=Y; //默认v为vX ,vYmax解决子弹不知为何越弹越高bug
			v=toward?lx:-lx;           //数值鬼才，子弹速度与人的宽度线性相关 
			Bullet=sf::RectangleShape(sf::Vector2f(Lx,Ly));  
		    if(team)Bullet.setFillColor(sf::Color(255,0,50));
		    else Bullet.setFillColor(sf::Color(0,100,50));
			Bullet.setPosition(x,y); 
			vY=0;
		}else if(fall==2){
			x=X;y=Y;team=Team;Ymax=Y;
			v=toward?lx/3*2:-lx/3*2;
			Bullet=sf::RectangleShape(sf::Vector2f(Lx*1.5,Ly*1.5));  
		    if(team)Bullet.setFillColor(sf::Color(255,0,50));
		    else Bullet.setFillColor(sf::Color(0,100,50));
			Bullet.setPosition(x,y); 
			vY=0;
		}
    }
	void crash(float X,float Y,bool &bulletlist,int &blood,float &xV,float &v,int&p,int of){	//of存对手的fall状态 
																								//a的子弹则是b的X,Y;  b的子弹则是a的X,Y ;xV是用来做受击冲力的                                          
		if(fall==1){
			x+=v; 
			if(stage[(int)x+Lx][(int)y+Ly]==1||stage[(int)x+Lx][(int)y]==1||stage[(int)x+Lx][(int)y+Ly/2]==1||
			stage[(int)x+Lx][(int)y+Ly]==4||stage[(int)x+Lx][(int)y]==4||stage[(int)x+Lx][(int)y+Ly/2]==4||
			stage[(int)x+Lx][(int)y+Ly]==5||stage[(int)x+Lx][(int)y]==5||stage[(int)x+Lx][(int)y+Ly/2]==5){
	    		x-=v;//x方向弹跳 
				v=-v;
				x+=v;
			}
	    	vY+=1;///重洋建议做子弹抛物线 
	    	y+=vY;
	    	if(stage[(int)x+Lx][(int)y+Ly]==1||stage[(int)x][(int)y+Ly]==1||stage[(int)x+Lx/2][(int)y+Ly]==1){
	    		y-=vY;
				vY=-vY;
				y+=vY;
			}
			if(y<Ymax){
				y=Ymax;vY=0;
			}
			Bullet.setPosition(x,y);
			if(x<=0||x+Lx>=stagex||y>stagey){
				bulletlist=0;
			}
			if(!(x+Lx<X||x>X+lx||y+Ly<Y||y>Y+ly)&&of){ 
				blood-=30;                        ////撞人 
				bulletlist=0;
				xV+=v;
				if(of==2)xV+=5*v;
				sgun_Up.stop();
        		sgun_Up.play();
				
		    }

		}else if(fall==2){
			x+=v/2; 
			if(stage[(int)x+Lx][(int)y+Ly]==1||stage[(int)x+Lx][(int)y]==1||stage[(int)x+Lx][(int)y+Ly/2]==1){
	    		x-=v;//x方向弹跳 
				v=-v;
				x+=v; 
			}
	    	vY+=0.3;///重洋建议做子弹抛物线 
	    	y+=vY;
	    	if(stage[(int)x+Lx][(int)y+Ly]==1||stage[(int)x+Lx][(int)y]==1||stage[(int)x+Lx][(int)y+Ly/2]==1||
			stage[(int)x+Lx][(int)y+Ly]==4||stage[(int)x+Lx][(int)y]==4||stage[(int)x+Lx][(int)y+Ly/2]==4||
			stage[(int)x+Lx][(int)y+Ly]==5||stage[(int)x+Lx][(int)y]==5||stage[(int)x+Lx][(int)y+Ly/2]==5){
	    		y-=vY;
				vY=-vY;
				y+=vY;
				if(vY>18||vY<-18){                                     //爆炸 
					
					if(team){									  //爆炸
						bF[p].make(x,y,team);p++;
						p=p%30;
					}else{
						aF[p].make(x,y,team);p++;
						p=p%30;
					}
				} 
			}if(y<Ymax){
				y=Ymax;vY=0;
			}
			Bullet.setPosition(x,y);
			if(x<=0||x+Lx>=stagex||y>stagey){
				bulletlist=0;
			}
			if(!(vY>18||vY<-18)){                                    
				if(!(x+Lx<X||x>X+lx||y+Ly<Y||y>Y+ly)&&of){ 
					blood-=10;                        ////撞人 
					bulletlist=0;
					xV+=v;
					if(of==2)xV+=5*v;
				 	sgun_Up.stop();
        			sgun_Up.play();
		   		} 
			} 
		}
	} 
}aB[20],bB[20];

struct player{
	bool bulletlist[40]; //储存40个子弹是否正在飞行，0为没有飞，1为正在飞 
	int fall;                                                   //储存人的高地状态：1为常规，0为坠落，2为特殊射击 
	float x,y,xV,yV,xA,yA;
	float angle;												//这是眩晕状态的小星星相对人头顶的坐标 
	int Blood;
	int jump;//二段跳设计 
	int bulletN;
	bool toward;//0向左，1向右边 
	bool team;
	bool onFloat;             		 //0表示不在移动浮板上，1表示在 
	int timing[10];         	  //各种CD或者sta变量: 0为跳跃的sta(0表示冷却中，1表示待机)	                                                         
								  //1为子弹发射的CD,从50开始到1----0.5s一颗弹 	                                                          
					 	  		 //2为a弹夹指针,3为b弹夹指针 						                
					    		//4为a是否按下发射检定，5为b是否按下发射检定 ，1=没有按下，0=正在按下 
	sf::RectangleShape body;
	sf::RectangleShape wepon;
	sf::RectangleShape blood;
	sf::RectangleShape bulletshape;
	sf::Texture th;
    sf::Sprite handsomeone;
    sf::Image ih;
    sf::Texture tu;
    sf::Sprite uglyone;
    sf::Image iu;
    sf::SoundBuffer gun;
	sf::Sound sgun_L;  // L键独占播放器
	sf::Sound sgun_F;  // F键独占播放器
	sf::SoundBuffer leg;
	sf::Sound sgun_Up;
	void make(int r,int b,int g,int setX,int setY,bool Team){
		gun.loadFromFile("qian.ogg");
		sgun_L.setBuffer(gun);
        sgun_F.setBuffer(gun);
        sgun_L.setVolume(100); sgun_F.setVolume(100);
        sgun_L.setLoop(false); sgun_F.setLoop(false);
        
        leg.loadFromFile("Jump.ogg");
		sgun_Up.setBuffer(leg);
        sgun_Up.setVolume(10); 
        sgun_Up.setLoop(false); 
		
		ih.loadFromFile("teamer3.jpg");
		ih.createMaskFromColor(sf::Color(255,255,255));
        th.loadFromImage(ih);
        handsomeone.setTexture(th);
        handsomeone.setScale(lx/(2.0*th.getSize().x),ly/(3.0*th.getSize().y*2));
        iu.loadFromFile("teamer4.jpg");
        iu.createMaskFromColor(sf::Color(255,255,255));
        tu.loadFromImage(iu);
        uglyone.setTexture(tu);
        uglyone.setScale(lx/(2.0*tu.getSize().x),ly/(3.0*tu.getSize().y*2));
		angle=0;
		
		fall=1;
		onFloat=0;
		team=Team;bulletN=6;
		toward=team?0:1;
	    body=sf::RectangleShape(sf::Vector2f(lx,ly));  
	    body.setFillColor(sf::Color(r,b,g));
		x=setX;y=setY;
		xV=0;yV=0;xA=0;yA=0;
	    body.setPosition(x,y);
	    wepon=sf::RectangleShape(sf::Vector2f(Lx,Ly));//武器的位置大小颜色设置 ,长为(lx+Lx)*0.8,宽为Ly 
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
    void upBullet(int Fall,sf::RenderWindow &window){  //上弹 
	    if(Fall==1){
			if(timing[1]==0&&bulletN<5){
	    		timing[1]=30;
	    		bulletN++;
			}else if(timing[1]>0){
				timing[1]--;
			}
			bulletshape=sf::RectangleShape(sf::Vector2f((int)lx*bulletN/5,5));
			bulletshape.setFillColor(sf::Color(100,150,130));
			bulletshape.setPosition(x,y-10);
		}else if(Fall==0){ 
			angle+=0.15;
			if(angle>6.283)angle-=6.283;
			bulletN=0; 
			bulletshape=sf::RectangleShape(sf::Vector2f((int)lx*3,2));
			bulletshape.setFillColor(sf::Color(0,0,0,0));
			bulletshape.setPosition(x-lx,y-15);
			int x1=x+lx/2+lx/2*std::cos(angle)-6,y1=y-20+5*std::cos(angle),
			    x2=x+lx/2+lx/2*std::sin(angle+3.1415)-6,y2=y-20+5*std::cos(angle+3.1415);
			handsomeone.setPosition(x1,y1);
			uglyone.setPosition(x2,y2);
			window.draw(handsomeone);
			window.draw(uglyone);
		}else if(Fall==2){
			angle+=0.1;
			if(bulletN>1)bulletN=1; 
			if(timing[1]==0&&bulletN<1){
	    		timing[1]=80;
	    		bulletN++;
			}else if(timing[1]>0){
				timing[1]--;
			}
			bulletshape=sf::RectangleShape(sf::Vector2f((int)lx*bulletN/1,10));
			bulletshape.setFillColor(sf::Color(230,220,30));
			bulletshape.setPosition(x,y-15);
		}
		window.draw(bulletshape);
	}
	void xMove(int Fall) {// 每帧重置 xA，防止残留导致自动移动
		if(Fall==1){
		    xA = 0;
		    if(team == 0) {
		        if(sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
		            xA = -0.9;
		            toward = 0;
		        }
		        if(sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
		            xA = 0.9;
		            toward = 1;
		        }
		    }
		    else {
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
		    float friction = -0.18 * xV;
		    xV += xA + friction;
		    if(std::abs(xV) < 0.05) xV = 0; // 如果速度非常小，就清零，避免自动漂移
		    x += xV;  
		    if(x < 0 || x > stagex - lx
			||(stage[(int)x][(int)y]==1||stage[(int)x][(int)y+ly*3/4]==1)||(stage[(int)x+lx][(int)y]==1||stage[(int)x+lx][(int)y+ly*3/4]==1)
			||(stage[(int)x][(int)y]==4||stage[(int)x][(int)y+ly*3/4]==4)||(stage[(int)x+lx][(int)y]==4||stage[(int)x+lx][(int)y+ly*3/4]==4)
			||(stage[(int)x][(int)y]==6||stage[(int)x][(int)y+ly*3/4]==6)||(stage[(int)x+lx][(int)y]==6||stage[(int)x+lx][(int)y+ly*3/4]==6))
			
			 x -= xV;
		    	    
		    if((stage[(int)x][(int)y]==3 ||  stage[(int)x][(int)y+ly*3/4]==3)&&!toward)   //向左碰到地刺，向上崩 
			{
				//xV+=15;
				yV-=10;
				Blood-=25;
				sgun_Up.stop();
        		sgun_Up.play();
			}else if((stage[(int)x+lx][(int)y]==3 || stage[(int)x+lx][(int)y+ly*3/4]==3)&&toward){
				//xV-=15;
				yV+=10;
				Blood-=25;
				sgun_Up.stop();
        		sgun_Up.play();
			}
	
			
			body.setPosition(x, y);
		    wepon.setPosition(x + (toward ? lx : -Lx), y + 10);
		}else if(Fall==0){
			if(x<1000){
					x+=xV;
					toward=1;
				}else{
					x-=xV;
					toward=0;
				}
			 
		}else if(Fall==2){
			xA = 0;
		    if(team == 0) {
		        if(sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
		            xA = -0.9;
		            toward = 0;
		        }
		        if(sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
		            xA = 0.9;
		            toward = 1;
		        }
		    }
		    else {
		        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
		            xA = -0.9;
		            toward = 0;
		        }
		        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
		            xA = 0.9;
		            toward = 1;
		        }
		    }
		    float friction = -0.5 * xV;
		    xV += xA + friction;
		    if(std::abs(xV) < 0.05) xV = 0; // 如果速度非常小，就清零，避免自动漂移
		    x += xV;
		    if(x+lx<900||x>1100){
		    	fall=0;
				xV=-2;
				yV=0;
				yA=0;
				xA=0;
			} 
		}
	} 
    void handleEvent(sf::Event event,int Fall){
		if(Fall==1){ 
		    if(event.type == sf::Event::KeyPressed){
		        if(!team&&event.key.code == sf::Keyboard::W){
	                if(jump && !timing[0]){
	                    jump--;
	                    timing[0] = 10;
	                    yV = -15;
	                }
	            }else if(team&&event.key.code == sf::Keyboard::Up){
		            if(jump && !timing[0]){
						jump--;
		                timing[0] = 10;
		                yV = -15;         
		            }
		        }
		    }
		}else if(Fall==0){
			
		}else if(Fall==2){
			if(event.type == sf::Event::KeyPressed){
		        if(!team&&event.key.code == sf::Keyboard::W){
	                if(jump && !timing[0]){
						jump--;
	                    timing[0] = 10;
	                    yV = -15;
	                }
	            }else if(team&&event.key.code == sf::Keyboard::Up){
		            if(jump && !timing[0]){

		                jump--;
		                timing[0] = 10;
		                yV = -15;         
		            }
		        }
		    }
		}
    }
	void yMove(int Fall) { //包含重力和加速度 速度 位移的更新 
		if(Fall==1||Fall==2){
			if(!(stage[(int)x][(int)y + ly]==1||stage[(int)x][(int)y + ly]==2||stage[(int)x][(int)y + ly]==5 || stage[(int)x][(int)y + ly]==4 ||
			stage[(int)x+lx][(int)y+ly]==1||stage[(int)x+lx][(int)y+ly]==2 || stage[(int)x+lx][(int)y+ly]==5 || stage[(int)x+lx][(int)y+ly]==4 ||
			stage[(int)x+lx/2][(int)y+ly]==1||stage[(int)x+lx/2][(int)y+ly]==5|| stage[(int)x+lx/2][(int)y+ly]==4||stage[(int)x+lx/2][(int)y+ly]==2)) //当不在墙，浮板上时 
			{ yA = 1;
			  if(!(stage[(int)x][(int)y + ly]==2 ||stage[(int)x+lx/2][(int)y+ly]==2||stage[(int)x+lx][(int)y+ly]==2)) {
			  	onFloat=0;
			  }
			  if(jump==2){
			  	jump=1;
			  }
			} // 下落
			else { 
				if(yV > 0) yV = 0;
				yA = 0;
				jump=2;
				// 人物贴合地面/浮板（处理stage=1和4）
				while(stage[(int)x][(int)y + ly]==1 || stage[(int)x][(int)y + ly]==4 ||
				      stage[(int)x+lx][(int)y+ly]==1 || stage[(int)x+lx][(int)y+ly]==4 ||
				      stage[(int)x+lx/2][(int)y+ly]==1 || stage[(int)x+lx/2][(int)y+ly]==4 ){
					y--;
				}
				if(stage[(int)x][(int)y + ly]==2 ||stage[(int)x+lx/2][(int)y+ly]==2||stage[(int)x+lx][(int)y+ly]==2 ) {
			  		onFloat=1;
			    }
			    if(stage[(int)x][(int)y + ly]==5|| stage[(int)x+lx][(int)y+ly]==5||stage[(int)x+lx/2][(int)y+ly]==5){//登上附魔台 
			    	fall=2; 
				}
			}
	
			yV += yA;
			y += yV;
			if(stage[(int)x][(int)y]==1 || stage[(int)x][(int)y]==4 ||  // 左头顶：墙/浮板
			   stage[(int)x+lx][(int)y]==1 || stage[(int)x+lx][(int)y]==4 ||  // 右头顶：墙/浮板
			   stage[(int)x+lx/2][(int)y]==1 || stage[(int)x+lx/2][(int)y]==4) // 头顶中间：墙/浮板
			   {
			   	
				while(stage[(int)x][(int)y]==1 || stage[(int)x][(int)y]==4 ||
				      stage[(int)x+lx][(int)y]==1 || stage[(int)x+lx][(int)y]==4 ||
				      stage[(int)x+lx/2][(int)y]==1 || stage[(int)x+lx/2][(int)y]==4){
					y++;
				}
				yV=0; // 重置纵向速度，避免持续碰撞
			}
			
			if(timing[0]!=0)timing[0]--;         //跳跃按键CD 
	    	if(stage[(int)x][(int)y+ly]==3 ||  stage[(int)x+lx][(int)y+ly]==3 || stage[(int)x+lx/2][(int)y+ly]==3)   //碰到地刺，向上崩 
			{
				while(stage[(int)x][(int)y+ly]==3 ||  stage[(int)x+lx][(int)y+ly]==3 || stage[(int)x+lx/2][(int)y+ly]==3)
				{
					y--;
				}
				yV=-15;                                                                                           //y方向反弹 
				//xV=toward?-10:10;
				Blood-=25;//扣血 
				sgun_Up.stop();
        		sgun_Up.play();
			}
			body.setPosition(x, y);
			wepon.setPosition(x + (toward ? lx : -Lx), y + 10);
		}else if(Fall==0){
			yA = 0.2;
			yV += yA;
			y += yV;		
	    	if(stage[(int)x][(int)y+ly]==3 ||  stage[(int)x+lx][(int)y+ly]==3 || stage[(int)x+lx/2][(int)y+ly]==3)   //碰到地刺，向上崩 
			{
				while(stage[(int)x][(int)y+ly]==3 ||  stage[(int)x+lx][(int)y+ly]==3 || stage[(int)x+lx/2][(int)y+ly]==3)
				{
					y--;
				}
				yV=-7;                                                                                           //y方向反弹 
				xV=toward?-4:4;
				Blood-=25;//扣血 
				sgun_Up.stop();
        		sgun_Up.play();
			}
			if(stage[(int)x+lx][(int)y + ly]==1||stage[(int)x+lx/2][(int)y + ly]==1||stage[(int)x][(int)y + ly]==1){
				fall=1;
				if(yV > 0) yV = 0;
				yA = 0;
				jump=2;
				// 人物贴合地面/浮板（处理stage=1和4）
				while(stage[(int)x][(int)y + ly]==1 || stage[(int)x][(int)y + ly]==4 ||
				      stage[(int)x+lx][(int)y+ly]==1 || stage[(int)x+lx][(int)y+ly]==4 ||
				      stage[(int)x+lx/2][(int)y+ly]==1 || stage[(int)x+lx/2][(int)y+ly]==4){
					y--;
				}
				if(stage[(int)x][(int)y + ly]==2 ||stage[(int)x+lx/2][(int)y+ly]==2||stage[(int)x+lx][(int)y+ly]==2 ) {
			  		onFloat=1;
			    }
			}
			body.setPosition(x, y);
			wepon.setPosition(x + (toward ? lx : -Lx), y + 10);
			
		}
	}

        
void shoot(bool team,const sf::Event& event){
        
    if (event.type == sf::Event::KeyReleased) {
        if (event.key.code == sf::Keyboard::L) {
            timing[5] = 1;
        }
        if (event.key.code == sf::Keyboard::F) {
            timing[4] = 1;
        }
    }

	if(fall==1){
		if(team){//b的子弹 L键
			if(timing[5]&&event.type==sf::Event::KeyPressed&&event.key.code==sf::Keyboard::L&&bulletN>0){
				sgun_L.stop();
        		sgun_L.play();
				xV+=toward?-15:15;
				timing[5]=0;
				bulletN--;
				bB[timing[3]].make(toward?x+lx+lx:x-lx-Lx,y+10,toward,team,fall);
				bulletlist[timing[3]]=1;
				if(timing[3]==19)timing[3]=0;
				else timing[3]++;	
			}
		}else{//a的子弹 F键
			if(timing[4]&&event.type==sf::Event::KeyPressed&&event.key.code==sf::Keyboard::F&&bulletN>0){
				sgun_F.stop();
				sgun_F.play();
				xV+=toward?-15:15;
				timing[4]=0;
				bulletN--;
				aB[timing[2]].make(toward?x+lx+lx:x-lx-Lx,y+10,toward,team,fall);
				bulletlist[timing[2]]=1;
				if(timing[2]==19)timing[2]=0;
				else timing[2]++;	
			}
		}
	}else if(fall==0){
		
	}else if(fall==2){
		if(team){//b的子弹 L键
			if(timing[5]&&event.type==sf::Event::KeyPressed&&event.key.code==sf::Keyboard::L&&bulletN>0){
				sgun_L.stop();
        		sgun_L.play();
				timing[5]=0;
				bulletN--;
				bB[timing[3]].make(x+lx/2,y+ly/2,toward,team,fall);
				bulletlist[timing[3]]=1;
				if(timing[3]==19)timing[3]=0;
				else timing[3]++;	
			}
		}else{//a的子弹 F键
			if(timing[4]&&event.type==sf::Event::KeyPressed&&event.key.code==sf::Keyboard::F&&bulletN>0){
				sgun_F.stop();
				sgun_F.play();
				timing[4]=0;
				bulletN--;
				aB[timing[2]].make(x+lx/2,y+ly/2,toward,team,fall);
				bulletlist[timing[2]]=1;
				if(timing[2]==19)timing[2]=0;
				else timing[2]++;	
			}
		}
	}
}
}a,b;

struct Wrap {
    sf::ConvexShape wrap;
    sf::ConvexShape wrap2;
    sf::ConvexShape wrap3;
    int x, y; // 左下顶点坐标
    int width, height;
    Wrap() {
        wrap.setPointCount(3); // 设置为三角形
        wrap.setFillColor(sf::Color::Green); // 默认绿色
        wrap2.setPointCount(3); // 设置为三角形
        wrap2.setFillColor(sf::Color::Green); // 默认绿色
        wrap3.setPointCount(3); // 设置为三角形
        wrap3.setFillColor(sf::Color::Green); // 默认绿色
        
    }
    void setPosition(int X, int Y, int Width, int Height) {
        x = X;
        y = Y;
        width = Width;
        height = Height;
        wrap.setPoint(0, sf::Vector2f(x, y));               // 左下
        wrap.setPoint(1, sf::Vector2f(x + width, y));       // 右下
        wrap.setPoint(2, sf::Vector2f(x + width/2, y - height)); // 上顶点
        wrap2.setPoint(0, sf::Vector2f(x+width, y));               // 左下
        wrap2.setPoint(1, sf::Vector2f(x + 2*width, y));       // 右下
        wrap2.setPoint(2, sf::Vector2f(x +width+ width/2, y - height)); // 上顶点
        wrap3.setPoint(0, sf::Vector2f(x+2*width, y));               // 左下
        wrap3.setPoint(1, sf::Vector2f(x +3* width, y));       // 右下
        wrap3.setPoint(2, sf::Vector2f(x + 2*width+width/2, y - height)); // 上顶点
    }
    void judge() {
    	int wrapX = (int)wrap.getPoint(0).x;
        int wrapY = (int)wrap.getPoint(2).y;  // 顶点y值（最高点）
        int wrapWidth = (int)(wrap.getPoint(1).x - wrap.getPoint(0).x);
        int wrapHeight = (int)(wrap.getPoint(0).y - wrap.getPoint(2).y);  // 高度=底边y-顶点
    	for(int i = wrapX; i < wrapX + 3*wrapWidth; i++){
        for(int j = wrapY; j < wrapY + wrapHeight; j++){
        if(i >= 0 && i < stagex && j >= 0 && j < stagey){
            stage[i][j] = 3;                                   // 标记碰撞区域////
        }
    }
}
	}
    void make(sf::RenderWindow&window){
        	window.draw(wrap);
        	window.draw(wrap2);
        	window.draw(wrap3);
		}
}e,f,d,g,n,m;
bool saveGameData() {                                                      //存档功能 
    std::ofstream saveFile("saving.dat", std::ios::binary);//dat 是二进制文件后缀 
    // 存档玩家a 完整数据
    saveFile.write((char*)&a.x, sizeof(a.x));
    saveFile.write((char*)&a.y, sizeof(a.y));
    saveFile.write((char*)&a.xV, sizeof(a.xV));
    saveFile.write((char*)&a.yV, sizeof(a.yV));
    saveFile.write((char*)&a.Blood, sizeof(a.Blood));
    saveFile.write((char*)&a.fall, sizeof(a.fall));
    saveFile.write((char*)&a.toward, sizeof(a.toward));
    saveFile.write((char*)&a.onFloat, sizeof(a.onFloat));
    saveFile.write((char*)&a.jump, sizeof(a.jump));
    saveFile.write((char*)&a.bulletN, sizeof(a.bulletN));
    saveFile.write((char*)a.timing, sizeof(a.timing));
    saveFile.write((char*)a.bulletlist, sizeof(a.bulletlist));

    // 存档玩家b 完整数据
    saveFile.write((char*)&b.x, sizeof(b.x));
    saveFile.write((char*)&b.y, sizeof(b.y));
    saveFile.write((char*)&b.xV, sizeof(b.xV));
    saveFile.write((char*)&b.yV, sizeof(b.yV));
    saveFile.write((char*)&b.Blood, sizeof(b.Blood));
    saveFile.write((char*)&b.fall, sizeof(b.fall));
    saveFile.write((char*)&b.toward, sizeof(b.toward));
    saveFile.write((char*)&b.onFloat, sizeof(b.onFloat));
    saveFile.write((char*)&b.jump, sizeof(b.jump));
    saveFile.write((char*)&b.bulletN, sizeof(b.bulletN));
    saveFile.write((char*)b.timing, sizeof(b.timing));
    saveFile.write((char*)b.bulletlist, sizeof(b.bulletlist));

    // 存档移动浮板数据
    saveFile.write((char*)&board.x, sizeof(board.x));
    saveFile.write((char*)&board.y, sizeof(board.y));
    saveFile.write((char*)&board.dir, sizeof(board.dir));
    saveFile.write((char*)&board.speed, sizeof(board.speed));
    saveFile.write((char*)&a.team,sizeof(a.team));
    saveFile.write((char*)&b.team,sizeof(b.team));
    saveFile.close();
    return true;
}

bool loadGameData() {//读档功能 
    std::ifstream loadFile("saving.dat", std::ios::binary);//dat是二进制文件后缀 
    // 读档玩家a 完整数据
    loadFile.read((char*)&a.x, sizeof(a.x));//读取存储位置 
    loadFile.read((char*)&a.y, sizeof(a.y));
    loadFile.read((char*)&a.xV, sizeof(a.xV));
    loadFile.read((char*)&a.yV, sizeof(a.yV));
    loadFile.read((char*)&a.Blood, sizeof(a.Blood));
    loadFile.read((char*)&a.fall, sizeof(a.fall));//读取存储落地状态 
    loadFile.read((char*)&a.toward, sizeof(a.toward));
    loadFile.read((char*)&a.onFloat, sizeof(a.onFloat));
    loadFile.read((char*)&a.jump, sizeof(a.jump));
    loadFile.read((char*)&a.bulletN, sizeof(a.bulletN));
    loadFile.read((char*)a.timing, sizeof(a.timing));
    loadFile.read((char*)a.bulletlist, sizeof(a.bulletlist));//读取存储子弹状态 

    // 读档玩家b 完整数据
    loadFile.read((char*)&b.x, sizeof(b.x));
    loadFile.read((char*)&b.y, sizeof(b.y));
    loadFile.read((char*)&b.xV, sizeof(b.xV));
    loadFile.read((char*)&b.yV, sizeof(b.yV));
    loadFile.read((char*)&b.Blood, sizeof(b.Blood));
    loadFile.read((char*)&b.fall, sizeof(b.fall));
    loadFile.read((char*)&b.toward, sizeof(b.toward));
    loadFile.read((char*)&b.onFloat, sizeof(b.onFloat));
    loadFile.read((char*)&b.jump, sizeof(b.jump));
    loadFile.read((char*)&b.bulletN, sizeof(b.bulletN));
    loadFile.read((char*)b.timing, sizeof(b.timing));
    loadFile.read((char*)b.bulletlist, sizeof(b.bulletlist));

    // 读档移动浮板数据
    loadFile.read((char*)&board.x, sizeof(board.x));
    loadFile.read((char*)&board.y, sizeof(board.y));
    loadFile.read((char*)&board.dir, sizeof(board.dir));
    loadFile.read((char*)&board.speed, sizeof(board.speed));
    loadFile.read((char*)&a.team,sizeof(a.team));
    loadFile.read((char*)&b.team,sizeof(b.team));

    loadFile.close();// 重新创建玩家a的身体和武器形状
	a.body = sf::RectangleShape(sf::Vector2f(lx, ly));
	a.body.setFillColor(sf::Color(0,255,50));
	a.body.setPosition(a.x, a.y);
	a.wepon = sf::RectangleShape(sf::Vector2f(Lx, Ly));
	a.wepon.setFillColor(sf::Color(0,0,0));
	a.wepon.setPosition(a.x + (a.toward ? lx : -Lx), a.y + 10);
	// 重新创建玩家b的身体和武器形状
	b.body = sf::RectangleShape(sf::Vector2f(lx, ly));
	b.body.setFillColor(sf::Color(255,0,50));
	b.body.setPosition(b.x, b.y);
	b.wepon = sf::RectangleShape(sf::Vector2f(Lx, Ly));
	b.wepon.setFillColor(sf::Color(0,0,0));
	b.wepon.setPosition(b.x + (b.toward ? lx : -Lx), b.y + 10);
    
    board.shape.setPosition(board.x, board.y);
    return true;
}

int main(){
	int time=0,timed; 
	sf::Music bkgmusic;
    bkgmusic.openFromFile("hjm.ogg");
	//bkgmusic.setLoop(true); 

    sf::SoundBuffer overBuffer;
    sf::Sound overSound;
    bool isOverSoundPlayed = false; // 标记结束音效是否已播放
	overBuffer.loadFromFile("over.ogg");
    overSound.setBuffer(overBuffer);
	int p1=0,p2=0;
	for(int i=0;i<30;i++)aF[i].r=-1;for(int i=0;i<30;i++)bF[i].r=-1;
	
    board.init();
	
	for(int i=0;i<stagex;i++){                             /////不能删 
		for(int j=0;j<stagey;j++)stage[i][j]=0;
	}
	sf::RectangleShape board1;// 左上 
    sf::RectangleShape board2;//左 
    sf::RectangleShape board3;//右边 
    sf::RectangleShape board4;//右边 
    sf::RectangleShape board5;//左下 
	sf::RectangleShape wall5;//左小 
    sf::RectangleShape wall2;//左 
    sf::RectangleShape wall3;//右边 
    sf::RectangleShape wall4;//地桩 
    sf::RectangleShape wall;//天空   ////////////////静态背景物 
    board1.setSize(sf::Vector2f(180,5));
	board2.setSize(sf::Vector2f(250,5));
	board3.setSize(sf::Vector2f(200,5));	       
	board4.setSize(sf::Vector2f(180,5));
	board5=sf::RectangleShape(sf::Vector2f(150,5));
    wall2=sf::RectangleShape(sf::Vector2f(90,470));//左边墙体 
	wall=sf::RectangleShape(sf::Vector2f(200,5));//中间的浮板 
	wall4=sf::RectangleShape(sf::Vector2f(180,200));//地桩 
	wall3=sf::RectangleShape(sf::Vector2f(150,600));//右边墙体 
	wall5=sf::RectangleShape(sf::Vector2f(50,65));
	board1.setFillColor(sf::Color(0,0,0,30));	    
	board2.setFillColor(sf::Color(0,0,0,30));
	board3.setFillColor(sf::Color(0,0,0,30));   	
	board4.setFillColor(sf::Color(0,0,0,30));  
	board5.setFillColor(sf::Color(0,0,0,30));  
	board1.setPosition(500,300);     //左上 
	board2.setPosition(180,480); //左下 
	board3.setPosition(1300,570);//右中 
	board4.setPosition(1690,450);  //右上 
	board5.setPosition(600,600);//左中 
	
	wall.setPosition(900,200);
	wall.setFillColor(sf::Color(200,130,30));
	wall2.setFillColor(sf::Color(200,130,30));
	wall2.setPosition(0,290);
	wall3.setFillColor(sf::Color(200,130,30));
	wall3.setPosition(1900,300);
	wall4.setFillColor(sf::Color(253,221,170));
	wall4.setPosition(930,750);
	wall5.setPosition(50,795);
	wall5.setFillColor(sf::Color(200,130,30));
	
	int board1X = (int)board1.getPosition().x; 
    int board1Y = (int)board1.getPosition().y; 
    int board1Width = (int)board1.getSize().x; 
    //int board1Height = (int)board1.getSize().y; 
     
    int board2X = (int)board2.getPosition().x; 
    int board2Y = (int)board2.getPosition().y; 
    int board2Width = (int)board2.getSize().x; 
    //int board2Height = (int)board2.getSize().y; 
    
    int board3X = (int)board3.getPosition().x; 
    int board3Y = (int)board3.getPosition().y; 
    int board3Width = (int)board3.getSize().x; 
    //int board3Height = (int)board3.getSize().y; 
    
    int board4X = (int)board4.getPosition().x; // wall的x坐标
    int board4Y = (int)board4.getPosition().y; // wall的y坐标
    int board4Width = (int)board4.getSize().x; // wall的宽度
   // int board4Height = (int)board4.getSize().y; // wall的高度
    
    int board5X = (int)board5.getPosition().x; // wall的x坐标
    int board5Y = (int)board5.getPosition().y; // wall的y坐标
    int board5Width = (int)board5.getSize().x; // wall的宽度
    //int board5Height = (int)board5.getSize().y; // wall的高度
    
	int wallX = (int)wall.getPosition().x; 
    int wallY = (int)wall.getPosition().y; 
    int wallWidth = (int)wall.getSize().x; 
    int wallHeight = (int)wall.getSize().y; 
    
	int wallX2 = (int)wall2.getPosition().x; 
    int wallY2 = (int)wall2.getPosition().y; 
    int wallWidth2 = (int)wall2.getSize().x; 
    int wallHeight2 = (int)wall2.getSize().y; 
	
	int wallX3 = (int)wall3.getPosition().x; 
    int wallY3= (int)wall3.getPosition().y; 
    int wallWidth3 = (int)wall3.getSize().x; 
    int wallHeight3 = (int)wall3.getSize().y; 
    
    int wallX4 = (int)wall4.getPosition().x; 
    int wallY4= (int)wall4.getPosition().y; 
    int wallWidth4 = (int)wall4.getSize().x; 
    int wallHeight4 = (int)wall4.getSize().y; 
    
    int wallX5 = (int)wall5.getPosition().x; 
    int wallY5 = (int)wall5.getPosition().y; 
    int wallWidth5 = (int)wall5.getSize().x; 
    int wallHeight5 = (int)wall5.getSize().y; 
    
    for(int i=board1X; i<board1X+board1Width; i++){ // 遍历wall的x范围
        for(int j=board1Y; j<board1Y+40; j++){ // 遍历wall的y范围
            if(i>=0 && i<stagex && j>=0 && j<stagey){ // 防止数组越界
                stage[i][j] = 4;                     //碰到墙体区域状态为4，可以停留 
            }
        }
    }
    for(int i=board2X; i<board2X+board2Width; i++){ // 遍历wall的x范围
        for(int j=board2Y; j<board2Y+40; j++){ // 遍历wall的y范围
            if(i>=0 && i<stagex && j>=0 && j<stagey){ // 防止数组越界
                stage[i][j] = 4;                     //碰到墙体区域状态为4，可以停留 
            }
        }
    }
    for(int i=board3X; i<board3X+board3Width; i++){ // 遍历wall的x范围
        for(int j=board3Y; j<board3Y+40; j++){ // 遍历wall的y范围
            if(i>=0 && i<stagex && j>=0 && j<stagey){ // 防止数组越界
                stage[i][j] = 4;                     //碰到墙体区域状态为4，可以停留 
            }
        }
    }
    for(int i=board4X; i<board4X+board4Width; i++){ // 遍历wall的x范围
        for(int j=board4Y; j<board4Y+40; j++){ // 遍历wall的y范围
            if(i>=0 && i<stagex && j>=0 && j<stagey){ // 防止数组越界
                stage[i][j] = 4;                     //碰到墙体区域状态为4，可以停留 
            }
        }
    }
      for(int i=board5X; i<board5X+board5Width; i++){ // 遍历wall的x范围
        for(int j=board5Y; j<board5Y+40; j++){ // 遍历wall的y范围
            if(i>=0 && i<stagex && j>=0 && j<stagey){ // 防止数组越界
                stage[i][j] = 4;                     //碰到墙体区域状态为4，可以停留 
            }
        }
    }
    for(int i=wallX; i<wallX+wallWidth; i++){ // 遍历wall的x范围
        for(int j=wallY; j<wallY+40; j++){ // 遍历wall的y范围
            if(i>=0 && i<stagex && j>=0 && j<stagey){ // 防止数组越界
                stage[i][j] = 5;                     //高空浮板 ，中心站立处 
            }
        }
    }
    for(int i=wallX2; i<wallX2+wallWidth2; i++){ // 遍历wall的x范围
        for(int j=wallY2; j<wallY2+wallHeight2; j++){ // 遍历wall的y范围
            if(i>=0 && i<stagex && j>=0 && j<stagey){ // 防止数组越界
                stage[i][j] = 1;                     //碰到墙体区域状态为1，可以停留 可以 
            }
        }
    }
    for(int i=wallX3; i<wallX3+wallWidth3; i++){ // 遍历wall的x范围
        for(int j=wallY3; j<wallY3+wallHeight3; j++){ // 遍历wall的y范围
            if(i>=0 && i<stagex && j>=0 && j<stagey){ // 防止数组越界
                stage[i][j] = 1;                     //碰到墙体区域状态为1，可以停留 可以 
            }
        }
    }
    for(int i=wallX4; i<wallX4+wallWidth4; i++){ // 遍历wall的x范围
        for(int j=wallY4; j<wallY4+wallHeight4; j++){ // 遍历wall的y范围
            if(i>=0 && i<stagex && j>=0 && j<stagey){ // 防止数组越界
                stage[i][j] = 1;                     //碰到墙体区域状态为?，可以停留 
            }
        }
    }
    for(int i=wallX5; i<wallX5+wallWidth5; i++){ // 遍历wall的x范围
        for(int j=wallY5; j<wallY5+wallHeight5; j++){ // 遍历wall的y范围
            if(i>=0 && i<stagex && j>=0 && j<stagey){ // 防止数组越界
                stage[i][j] = 6;                     //碰到墙体区域状态为?，可以停留 
            }
        }
    }
    
	dusty=ground;
	sf::RenderWindow window(sf::VideoMode(stagex,stagey),"Oil Car Fighting WSTH");
	sf::RectangleShape earth;
	earth=sf::RectangleShape(sf::Vector2f(stagex,ground/2));
	earth.setPosition(0,stagey-ground/2);
	earth.setFillColor(sf::Color(200,130,30));
	for(int i=0;i<stagex;i++){
		for(int j=stagey-ground/2;j<stagey;j++)stage[i][j]=1; 
	}
	back.make();
	teamers.make1();
	
	
    e.setPosition(300, 900, 30, 40); // 左下(300,900)，宽60，高40
    e.judge();
    f.setPosition(750, 900, 30, 40); // 左下(750,900)，宽80，高50
    f.judge();
    d.setPosition(660,900,30,40);
    d.judge();
    g.setPosition(390,900,30,40);
    g.judge();
    n.setPosition(0,290,5,4);
    n.judge();
    m.setPosition(1950,300,200,4);
    m.judge();    
	waiting.write();//静态物质 
	                  
	sta = 0;// 明确初始化sta为0（待机状态）
	
	 
	sf::Clock clock;//Clock函数，可以调用计算机的计时
	while(window.isOpen()){//当窗口开着时 
		float s=clock.restart().asSeconds();//每一帧获取的时间差
		sf::Event event; 
		while(window.pollEvent(event))
		{
			if(event.type==sf::Event::Closed)window.close();//调用关闭函数 
			
			// 待机界面按L键读档
			
			
			switch(sta){ 
				case 1:{
		    		a.shoot(0,event);
		    		a.handleEvent(event,a.fall);
		    		b.handleEvent(event,b.fall);
		    		b.shoot(1,event);
		    		if(event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::S) {       //游戏界面存档 
			 		   saveGameData();
					}
		    		break;}
		     	case 0:{
		    	    if(event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left){
		    	    	sf::Vector2i mouseClickPos=sf::Mouse::getPosition(window);//判断鼠标点击的位置 
		    	    	if(waiting.isText2Clicked(mouseClickPos,window)) {
		    	    		sta=2;
		    	    		a.make(0,255,50,stagex/2-40,0,0);
    						b.make(255,0,50,stagex/2+40,0,1);
						}
						else if(waiting.isText5Clicked(mouseClickPos,window)){
							sta=3;
						}
		    	    	else{
		    	    		sta=1;
		    	    		a.make(0,255,50,stagex/2-40,0,0);
       						b.make(255,0,50,stagex/2+40,0,1);
						}
		    		}
					sta2=1;
					if(a.Blood<=0||b.Blood<=0){
						a.Blood=900;
						b.Blood=900;
					}
					if(event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::L) {
					    if(loadGameData()) {
					        sta = 1;                     // 读档成功直接进入游戏
					    }
					}
	    		    break;}
	    		case 3:{
	    			if(event.type==sf::Event::MouseButtonPressed&&event.mouseButton.button==sf::Mouse::Left){
	        			sta=0;
	    		    }
	    			break;
	    		}
	    		case 2:{
	    			a.shoot(0,event);
		    		a.handleEvent(event,a.fall);
		    		b.handleEvent(event,b.fall);
		    		b.shoot(1,event);
	    			if(event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left){
	    		    	sta = 0; // 游戏介绍界面后到团队界面 
						for(int i=0;i<39;i++){
					   	 a.bulletlist[i]=0;
					   	 b.bulletlist[i]=0;
						}
						for(int i=0;i<30;i++){
						    aF[i].r=-1;
						    bF[i].r=-1;
						}
	    		    }
		    		break;
		    	}
    			case 4:{
	    			if(event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left){
		    			sta=0;
			    	}
	    			break;
		    	}
    		};
		}
		if (bkgmusic.getStatus() != sf::Music::Playing) {
            if(sta == 0 || sta == 1 || sta == 2) {
                bkgmusic.play(); // 待机/游戏中播放背景音乐
            }
        } else {
            if(sta == 4) {
                bkgmusic.stop(); // 团队/结束界面停止背景音乐
            }
        }
		window.clear(); 
		
		
	    
	    
	    
		switch(sta){
			case 0:{window.draw(back.sky0);
		        window.draw(earth);
		        waiting.draw(window); // 待机时只显示文字
		        waiting.update(s);
		        isOverSoundPlayed = 0;
				break;
			}
			case 2:{	

			    window.draw(back.Sky);	     
				 
	
		        
		        window.draw(back.sky9);
		       
		        window.draw(wall2);
		        window.draw(wall3);
		        window.draw(wall4);
		        window.draw(wall2);
		        window.draw(wall5);
		        window.draw(back.sky7);
		        window.draw(back.sky8);
		        window.draw(back.sky12);
		        window.draw(back.sky13);
		        
				
			
			    e.make(window);
			    f.make(window);
			    d.make(window);
			    g.make(window); 
			    window.draw(back.sky6);
				
				window.draw(back.sky10);
				a.xMove(a.fall);
				a.yMove(a.fall);


				for(int i=0;i<39;i++){
				    if(a.bulletlist[i]){
				        aB[i].crash(b.x,b.y,a.bulletlist[i],b.Blood,b.xV,aB[i].v,p1,b.fall);
				        window.draw(aB[i].Bullet);
					}
				} 
				for(int i=0;i<30;i++){
				    if(aF[i].r!=-1){
				        aF[i].develope(window,b.Blood,b.xV,b.x,b.y,b.fall);
					}
				} 
				b.xMove(b.fall);
				b.yMove(b.fall);

				for(int i=0;i<39;i++){
				    if(b.bulletlist[i]){
				        bB[i].crash(a.x,a.y,b.bulletlist[i],a.Blood,a.xV,bB[i].v,p2,a.fall);
				        window.draw(bB[i].Bullet);
				        }
				}
				for(int i=0;i<30;i++){
				    if(bF[i].r!=-1){
				        bF[i].develope(window,a.Blood,a.xV,a.x,a.y,a.fall);
					}
				}
				window.draw(back.sky14);
				window.draw(a.body);
                window.draw(a.wepon);
                a.upBullet(a.fall,window);
                window.draw(b.body);
                window.draw(b.wepon);
                b.upBullet(b.fall,window);
                window.draw(board.sky15);
				board.update(s,window,a.x,a.y,b.x,b.y,a.onFloat,b.onFloat);
                
				window.draw(back.sky5);		
				window.draw(back.sky2);
				window.draw(back.sky11);
				window.draw(back.sky3);
			    window.draw(back.sky4);
				window.draw(wall); 
				window.draw(board1);
		        window.draw(board2);
		        window.draw(board3);
			    window.draw(board4);
				window.draw(board5);
				
				break;
			}
			case 3:{
				window.draw(teamers.sky2);
				window.draw(teamers.sky3);
				break;
			}
			case 4:{
				if (!isOverSoundPlayed && overSound.getStatus() != sf::Sound::Playing) {
                    overSound.play();
                    isOverSoundPlayed = true;
                }
                waiting.update(s);
                sf::RectangleShape adead;
                sf::RectangleShape bdead;
   				if(timed<75){
					timed++;
					adead=sf::RectangleShape(sf::Vector2f(lx,ly));
            	    bdead=sf::RectangleShape(sf::Vector2f(lx,ly));
            	    adead.setFillColor(sf::Color(0,255,50,255));
            	    bdead.setFillColor(sf::Color(255,0,50,255));
            	    int dx=0,dy=0;
            		adead.setPosition(a.x+dx,a.y+dy);
             	    bdead.setPosition(b.x+dx,b.y+dy);	
					
			
				}else if(timed>=60&&timed<80){
					timed++;
					int dx=0,dy=0;
					if(a.Blood<=0){
						adead=sf::RectangleShape(sf::Vector2f(ly,lx));
						adead.setPosition(a.x+dx,a.y+dy+ly-lx);
					}else{
						adead=sf::RectangleShape(sf::Vector2f(lx,ly));
						adead.setPosition(a.x+dx,a.y+dy);
					}
					if(b.Blood<=0){
						bdead=sf::RectangleShape(sf::Vector2f(ly,lx));
						bdead.setPosition(b.x+dx,b.y+dy+ly-lx);
					}else{
						bdead=sf::RectangleShape(sf::Vector2f(lx,ly));
						bdead.setPosition(b.x+dx,b.y+dy);
					}
					adead.setFillColor(sf::Color(0,255,50,255));
            	    bdead.setFillColor(sf::Color(255,0,50,255));
            	    
            		
             	    

				}else if(timed>=80&&timed<330){
					timed+=10;
					int dx=0,dy=0;
					if(a.Blood<=0){
						adead=sf::RectangleShape(sf::Vector2f(ly,lx));
						adead.setPosition(a.x+dx,a.y+dy+ly-lx);
					}else{
						adead=sf::RectangleShape(sf::Vector2f(lx,ly));
						adead.setPosition(a.x+dx,a.y+dy);
					}
					if(b.Blood<=0){
						bdead=sf::RectangleShape(sf::Vector2f(ly,lx));
						bdead.setPosition(b.x+dx,b.y+dy+ly-lx);
					}else{
						bdead=sf::RectangleShape(sf::Vector2f(lx,ly));
						bdead.setPosition(b.x+dx,b.y+dy);
					}
					adead.setFillColor(sf::Color(0,255,50,335-timed));
            	    bdead.setFillColor(sf::Color(255,0,50,335-timed));
				}else{

				}
				window.draw(back.sky);
		      	window.draw(earth);
		      	window.draw(waiting.end);
		        window.draw(waiting.end1);
			    window.draw(adead);
			    window.draw(bdead);
				break;
			}
			case 1:{                        // 游戏逻辑只在sta=1时执行
//sta=4;timed=0;
				back.con(a.x,a.y,b.x,b.y,&back.x,&back.y,time);
    			if(a.Blood<=0||b.Blood<=0){
    				sta=4;
    				timed=0;
					for(int i=0;i<39;i++){
					    a.bulletlist[i]=0;
					    b.bulletlist[i]=0;
					}
					for(int i=0;i<30;i++){
					    aF[i].r=-1;
					    bF[i].r=-1;
					}
				}
		        window.draw(back.sky);	     
				 
		      
		       	 
		        
		        window.draw(back.sky9);
		       
		        window.draw(wall2);
		        window.draw(wall3);
		        window.draw(wall4);
		        window.draw(wall2);
		        window.draw(wall5);
		        window.draw(back.sky7);
		        window.draw(back.sky8);
		        window.draw(back.sky12);
		        window.draw(back.sky13);
		        
			
			
			    e.make(window);
			    f.make(window);
			    d.make(window);
			    g.make(window); 
			    window.draw(back.sky6);
				
				window.draw(back.sky10);
				a.xMove(a.fall);
				a.yMove(a.fall);

				a.blood=sf::RectangleShape(sf::Vector2f(a.Blood,25));
				a.blood.setFillColor(sf::Color(255,0,0));
				a.blood.setPosition(0,50);
				window.draw(a.blood);
				for(int i=0;i<39;i++){
				    if(a.bulletlist[i]){
				        aB[i].crash(b.x,b.y,a.bulletlist[i],b.Blood,b.xV,aB[i].v,p1,b.fall);
				        window.draw(aB[i].Bullet);
					}
				} 
				for(int i=0;i<30;i++){
				    if(aF[i].r!=-1){
				        aF[i].develope(window,b.Blood,b.xV,b.x,b.y,b.fall);
					}
				} 
				b.xMove(b.fall);
				b.yMove(b.fall);
				
				b.blood=sf::RectangleShape(sf::Vector2f(b.Blood,25));
				b.blood.setFillColor(sf::Color(255,0,0));
				b.blood.setPosition(stagex-b.Blood,50);
				window.draw(b.blood);
				for(int i=0;i<39;i++){
				    if(b.bulletlist[i]){
				        bB[i].crash(a.x,a.y,b.bulletlist[i],a.Blood,a.xV,bB[i].v,p2,a.fall);
				        window.draw(bB[i].Bullet);
				        }
				}
				for(int i=0;i<30;i++){
				    if(bF[i].r!=-1){
				        bF[i].develope(window,a.Blood,a.xV,a.x,a.y,a.fall);
					}
				}
				window.draw(back.sky14);	
				
				window.draw(a.body);
                window.draw(a.wepon);
                a.upBullet(a.fall,window);
                window.draw(b.body);
                window.draw(b.wepon);
                b.upBullet(b.fall,window);
                window.draw(board.sky15);
		        board.update(s,window,a.x,a.y,b.x,b.y,a.onFloat,b.onFloat);
			
				window.draw(back.sky5);		
				window.draw(back.sky2);
				window.draw(back.sky11);
				window.draw(back.sky3);
			    window.draw(back.sky4);
				window.draw(wall); 
				window.draw(board1);
		        window.draw(board2);
		        window.draw(board3);
			    window.draw(board4);
				window.draw(board5);
				window.draw(waiting.text4);
			
				break;
			}
		}; 
		window.display();
		Sleep(15);
	}
}
