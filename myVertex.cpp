#include "myVertex.h"
#include "myvector3d.h"
#include "myHalfedge.h"
#include "myFace.h"

myVertex::myVertex(void)
{
	point = NULL;
	originof = NULL;
	normal = new myVector3D(1.0,1.0,1.0);
}

myVertex::~myVertex(void)
{
	if (normal) delete normal;
}

void myVertex::computeNormal()
{
	/**** TODO ****/
	if (originof == NULL) {//si le vertex n'a même pas de sommet d'origine on arrête
		return;
	}
	myHalfedge* e = originof;
	normal->dX = 0;
	normal->dY = 0;
	normal->dZ = 0;
	int i = 0;
	do {
		if (e == NULL) break;
		if (e->adjacent_face != NULL) { //Ajouter la normal seulement si il y a un bien une face
			i++;
			*normal += *(e->adjacent_face->normal);
		}
		if (e->twin == NULL) break; //si il n'y a pas de twin on arrête
		e = e->twin->next;
	} while (e != originof && e != NULL);



	if(i>0){
		*normal = *normal / i;
	}

}
