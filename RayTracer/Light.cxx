

//lights for raytracer

#include <optional>






struct light {
// A for Ambient , P for Point light , D for Directional
char Ltype;
double intensity;	
std::optional<vec3> direction ;	
};

light light0 ={'A',0.2,std::nullopt};
light light1 ={'P',0.6, vec3{2,1,0}};
light light2 ={'D',0.2, vec3{1,4,4}};




light lights[] = {light0 ,light1 , light2};



std::pair<sphere*,float> ClosestIntersection(vec3 O, vec3 D, float t_min,float t_max);

vec3 ReflectRay(vec3 R , vec3 N){
	return vec3 ((N*2)*dot(N,R) - R);
	}


float lighting(vec3 P , vec3 N , vec3 V,int s ){
    float i=0.0 ;
    vec3 L;
    float t_max;
    for (light Light : lights){
    	if (Light.Ltype == 'A'){
    		i += Light.intensity;
    		}
    	else if (Light.Ltype == 'P'){
    	 L = Light.direction.value()-P ;
    	 t_max=1.0;
    	}
    	else {
    		L= Light.direction.value();
    		t_max = inf ;
    		}
    		
    		
    	//shadow check
    	auto [shadow_sphere, shadow_t] = ClosestIntersection(P, L, 0.001 ,t_max);
    	if (shadow_sphere != 0) {continue;}
    
    	
    	float n_dot_1 = dot (N,L);
    	if (n_dot_1 > 0 ){
    		i += Light.intensity * n_dot_1 / (magnitude(N) * magnitude(L));
    	}
    	
        //specular
        
        if ( s != -1 ) {
        	vec3 R= N * (dot (N,L) * 2) - L ;
        	float r_dot_v = dot (R,V) ;
        	if ( r_dot_v > 0 ) {
        		i += Light.intensity * pow (r_dot_v  / (magnitude(R) * magnitude(V)),s)  ;
        		
        		}
        	
        	}	
    	
    }
return i ;    
		
}






