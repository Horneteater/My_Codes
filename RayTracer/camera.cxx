
#include <cmath>

//camera can be moved freely
//just add to x , y , z respectively to move in that direction
vec3 O = {0.0, 0.0 ,0.0};

void forward(int s){
	O.z ++ ;
	}

void backward(int s){
	O.z -- ;
	}
	
void right(int s){
	O.x ++ ;
	}	
	
void left(int s){
	O.x -- ;
	}
	
void up(int s){
	O.y ++ ;
}

void down(int s){
	O.y -- ;
}
	
//ROTATION	
//clockwise rotation of scene in degress
float a=0.0 ; //z axis rotation 
float b=0.0 ; //y axis rotation
float c=0.0 ; // x axis rotation																											


/*
remeber y is up , z is front , x is right
*/

//turns degrees into radians
float deg(float r){return r * 0.01745329252 ;}


//rotation around x axis
mat3 Rx (float t){
	t=deg(t);
	mat3 rx = {{
		{ 1,  0 ,  0 },
	    {0  ,  std::cos(t) , - std::sin(t)},	
		{0 , std::sin (t) , std::cos (t)}
		}};
	return rx;}
	

	
//rotation around z axis
mat3 Rz (float t){
	t=deg(t);
	mat3 rz = {{
		{ std::cos (t),  - std::sin (t) ,  0 },
	    {std::sin (t)  ,  std::cos(t) , 0},	
		{0 , 0 , 1}
		}};
	return rz;}	
	
	
//rotation around y axis
mat3 Ry (float t){
	t=deg(t);
	mat3 zy = {{
		{ std::cos(t),  0 ,  std::sin(t) },
	    {0  ,  1 , 0},	
		{- std::sin(t) , 0 , std::cos (t)}
		}};
	return zy;}	

	
mat3 R(float a , float b , float c){
	return Rz(a) * Ry(b) * Rx(c);
				}			