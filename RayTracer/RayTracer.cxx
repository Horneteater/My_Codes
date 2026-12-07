


#include "typedefs.cxx"
#include <utility>

//canvas
int Cw = WIDTH;
int Ch = HEIGHT;


//viewport width, height , and distance from camera 

float Vw= 1.0 ;
float Vh = 1.0 ;
float d  = 1.0 ;





float inf = 9999.9 ;





#include "Scene.cxx"



#include "camera.cxx"








vec3 CanvasToViewport(int x, int y){
vec3 xyz= {
	xyz.x=(x)* Vw/Cw, 
	xyz.y=(y)*Vh/Ch  ,
    xyz.z=(d)};
return xyz;
}


color background_color={255 , 255 , 255};




#include "light.cxx"



	
std::pair<sphere*,float> ClosestIntersection(vec3 O, vec3 D, float t_min,float t_max) {
	 
	 float closest_t = inf;
	 
	 sphere* closest_sphere = nullptr  ;
	  
	 for (sphere& Sphere : Spheres){
	 	
	 float r=Sphere.radius ;
	 
	 vec3  CO = O - Sphere.center ;
	 
	 float a = dot(D,D) ;
	 
	 float b = 2 * dot(CO,D) ;
	 
	 float c = dot(CO,CO) - r*r ;
	 
	 float discr = b*b - 4 * a * c ;
	 
	 float t1; 
 	float t2;
 	
	 if (discr < 0) 
	 { t1 = inf ;
	  t2=inf; } 
	  
	 else{
	 t1 = (-b + std::sqrt(discr)) / (2*a);
	 t2 = (-b - std::sqrt(discr)) / (2*a);
	 }
	 
	 if (( t1>t_min and t1 < t_max) and t1<closest_t) {
	 	closest_t = t1 ;
	 closest_sphere = &Sphere;	}

	if (( t2>t_min and t2 < t_max) and t2<closest_t) {
		closest_t = t2 ;
	closest_sphere = &Sphere;	}


		
}
      return {closest_sphere, closest_t};

}
	 



	 
	 	
	 		
color TraceRay(vec3 O, vec3 D, float t_min,float t_max , int recursion_depth){
    auto CI = ClosestIntersection(O, D, t_min, t_max);

    sphere* closest_sphere = CI.first ;
    float closest_t = CI.second;

	if (closest_sphere== nullptr){
	return  background_color; 
	}
	
    vec3 P = O + (D *closest_t) ;
    
    vec3 N = P - closest_sphere->center  ;
    
    N=N/magnitude(N);
    
	color local_color = (closest_sphere->Color )* lighting(P,N , D * (-1) , closest_sphere->specularity) ;      
	
	float r=closest_sphere->reflectivity ;
	
	if (recursion_depth <= 0 or r <= 0) {
	return local_color	;
	}
	
	vec3 R=ReflectRay(D * (-1) , N) ;
	
	color reflected_color = TraceRay (P,R,0.001,inf , recursion_depth - 1) ;
	
	return local_color * (1 - r) + reflected_color *r ;
	
	
	
	}








void put_pixel(int x ,  int y , color C);




void RayTracermain(){

for (int Cx= -Cw/2 ; Cx < Cw/2 ; Cx++ ){
for (int Cy= -Ch/2 ; Cy < Ch/2 ; Cy++ ){
	
	
//R is for camera rotation 

vec3 D= R(a,b,c) * CanvasToViewport(Cx,Cy)	;


	
color Color = TraceRay (O , D , 1 , inf , 3);	

put_pixel(Cx,Cy,Color);
		
	}	
}	
	
}
