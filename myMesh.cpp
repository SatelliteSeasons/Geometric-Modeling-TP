#include "myMesh.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <map>
#include <utility>
#include <GL/glew.h>
#include "myvector3d.h"

using namespace std;

myMesh::myMesh(void)
{
	/**** TODO ****/

}


myMesh::~myMesh(void)
{
	/**** TODO ****/
	clear();
}

void myMesh::clear()
{
	for (unsigned int i = 0; i < vertices.size(); i++) if (vertices[i]) delete vertices[i];
	for (unsigned int i = 0; i < halfedges.size(); i++) if (halfedges[i]) delete halfedges[i];
	for (unsigned int i = 0; i < faces.size(); i++) if (faces[i]) delete faces[i];

	vector<myVertex *> empty_vertices;    vertices.swap(empty_vertices);
	vector<myHalfedge *> empty_halfedges; halfedges.swap(empty_halfedges);
	vector<myFace *> empty_faces;         faces.swap(empty_faces);
}

void myMesh::checkMesh()
{
	vector<myHalfedge *>::iterator it;
	for (it = halfedges.begin(); it != halfedges.end(); it++)
	{
		if ((*it)->twin == NULL)
			break;
	}
	if (it != halfedges.end())
		cout << "Error! Not all edges have their twins!\n";
	else cout << "Each edge has a twin!\n";
}


bool myMesh::readFile(std::string filename)
{
	string s, t, u;
	vector<int> faceids;
	myHalfedge **hedges;

	ifstream fin(filename);
	if (!fin.is_open()) {
		cout << "Unable to open file!\n";
		return false;
	}
	name = filename;

	map<pair<int, int>, myHalfedge *> twin_map;
	map<pair<int, int>, myHalfedge *>::iterator it;

	while (getline(fin, s))
	{
		stringstream myline(s);
		myline >> t;
		if (t == "g") {}
		else if (t == "v")
		{
			float x, y, z;
			myline >> x >> y >> z;
			cout << "v " << x << " " << y << " " << z << endl;
			myPoint3D* p = new myPoint3D(x, y, z);
			myVertex* v = new myVertex();
			v->point = p;
			vertices.push_back(v);
		}
		else if (t == "mtllib") {}
		else if (t == "usemtl") {}
		else if (t == "s") {}
		else if (t == "f")
		{
			faceids.clear();
			while (myline >> u) // read indices of vertices from a face into a container - it helps to access them later 
				faceids.push_back(atoi((u.substr(0, u.find("/"))).c_str()) - 1);
			if (faceids.size() < 3) // ignore degenerate faces
				continue;

			hedges = new myHalfedge * [faceids.size()]; // allocate the array for storing pointers to half-edges
			for (unsigned int i = 0; i < faceids.size(); i++)
				hedges[i] = new myHalfedge(); // pre-allocate new half-edges

			myFace* f = new myFace(); // allocate the new face
			f->adjacent_halfedge = hedges[0]; // connect the face with incident edge

			for (unsigned int i = 0; i < faceids.size(); i++)
			{
				int iplusone = (i + 1) % faceids.size();
				int iminusone = (i - 1 + faceids.size()) % faceids.size();

				// YOUR CODE COMES HERE!

				// connect prevs, and next
				hedges[i]->prev = hedges[iminusone];
				hedges[i]->next = hedges[iplusone];
				hedges[i]->adjacent_face = f;

				// search for the twins using twin_map
				twin_map.insert(make_pair(make_pair(faceids[i], faceids[iplusone]), hedges[i]));

				it = twin_map.find(make_pair(faceids[iplusone], faceids[i])); // égal objet ou twin_map.end() si pas trouvé
				if (it != twin_map.end()) {
					hedges[i]->twin = it->second;
					it->second->twin = hedges[i];
				}

				// set originof
				// push edges to halfedges in myMesh²²²²²²²²²²²²²²²²²²²²²²²²²²²²²²²²²²²²²
				if (vertices[faceids[i]]->originof == NULL) {
					vertices[faceids[i]]->originof = hedges[i];
				}
				hedges[i]->source = vertices[faceids[i]];

				halfedges.push_back(hedges[i]);

			}
			delete[] hedges;
			// push faces to faces in myMesh
			faces.push_back(f);

			cout << "f"; 
			while (myline >> u) cout << " " << atoi((u.substr(0, u.find("/"))).c_str());
			cout << endl;
			
		}
	}

	checkMesh();
	normalize();

	return true;
}


void myMesh::computeNormals()
{
	/**** TODO ****/
	for (myFace* face : faces) {
		face->computeNormal();
	}
	for(myVertex* vertex : vertices) {
		vertex->computeNormal();
	}
}

void myMesh::normalize()
{
	if (vertices.size() < 1) return;

	int tmpxmin = 0, tmpymin = 0, tmpzmin = 0, tmpxmax = 0, tmpymax = 0, tmpzmax = 0;

	for (unsigned int i = 0; i < vertices.size(); i++) {
		if (vertices[i]->point->X < vertices[tmpxmin]->point->X) tmpxmin = i;
		if (vertices[i]->point->X > vertices[tmpxmax]->point->X) tmpxmax = i;

		if (vertices[i]->point->Y < vertices[tmpymin]->point->Y) tmpymin = i;
		if (vertices[i]->point->Y > vertices[tmpymax]->point->Y) tmpymax = i;

		if (vertices[i]->point->Z < vertices[tmpzmin]->point->Z) tmpzmin = i;
		if (vertices[i]->point->Z > vertices[tmpzmax]->point->Z) tmpzmax = i;
	}

	double xmin = vertices[tmpxmin]->point->X, xmax = vertices[tmpxmax]->point->X,
		ymin = vertices[tmpymin]->point->Y, ymax = vertices[tmpymax]->point->Y,
		zmin = vertices[tmpzmin]->point->Z, zmax = vertices[tmpzmax]->point->Z;

	double scale = (xmax - xmin) > (ymax - ymin) ? (xmax - xmin) : (ymax - ymin);
	scale = scale > (zmax - zmin) ? scale : (zmax - zmin);

	for (unsigned int i = 0; i < vertices.size(); i++) {
		vertices[i]->point->X -= (xmax + xmin) / 2;
		vertices[i]->point->Y -= (ymax + ymin) / 2;
		vertices[i]->point->Z -= (zmax + zmin) / 2;

		vertices[i]->point->X /= scale;
		vertices[i]->point->Y /= scale;
		vertices[i]->point->Z /= scale;
	}
}


void myMesh::splitFaceTRIS(myFace *f, myPoint3D *p)
{
	/**** TODO ****/
}

void myMesh::splitEdge(myHalfedge *e1, myPoint3D *p)
{

	/**** TODO ****/
}

void myMesh::splitFaceQUADS(myFace *f, myPoint3D *p)
{
	/**** TODO ****/
}


void myMesh::subdivisionCatmullClark()
{
	/**** TODO ****/
}


void myMesh::triangulate()
{
	vector<myFace*> oldfaces = faces;
	for(int i = 0; i < oldfaces.size(); i++) {
		myFace* f = oldfaces[i];

		while (triangulate(f)) {  // Tant qu'on trouve une oreille
			myHalfedge* ear = f->adjacent_halfedge;
			myHalfedge* e2 = ear->next;
			myHalfedge* e3 = e2->next;
			myHalfedge* eLast = ear->prev;
			myFace* newTriangle = new myFace();
			myHalfedge* diagonal = new myHalfedge();
			myHalfedge* diagonalTwin = new myHalfedge();

			faces.push_back(newTriangle);
			halfedges.push_back(diagonal);
			halfedges.push_back(diagonalTwin);

			diagonal->twin = diagonalTwin;
			diagonalTwin->twin = diagonal;
			diagonal->source = e3->source;
			diagonalTwin->source = ear->source;

			newTriangle->adjacent_halfedge = ear; // chainer la nouvelle face
			diagonal->adjacent_face = newTriangle;
			ear->adjacent_face = newTriangle;
			e2->adjacent_face = newTriangle;
			ear->prev = diagonal;
			e2->next = diagonal;
			diagonal->prev = e2;
			diagonal->next = ear;

			f->adjacent_halfedge = diagonalTwin; // chainer l'ancienne face
			diagonalTwin->adjacent_face = f;
			eLast->next = diagonalTwin;
			e3->prev = diagonalTwin;
			diagonalTwin->prev = eLast;
			diagonalTwin->next = e3;



			newTriangle->computeNormal();
		}
	}
}

//return false if already triangle, true othewise.
bool myMesh::triangulate(myFace *f)
{
	myHalfedge* premier = f->adjacent_halfedge;

	if (premier == premier->next->next->next){ // si déjà triangle, on arrête
		return false;
	}
	myVector3D normaleFace(0, 0, 0);
	myHalfedge* courant = premier;
	do {
		myPoint3D* curr = courant->source->point;
		myPoint3D* next = courant->next->source->point;
		normaleFace.dX += (curr->Y - next->Y) * (curr->Z + next->Z);
		normaleFace.dY += (curr->Z - next->Z) * (curr->X + next->X);
		normaleFace.dZ += (curr->X - next->X) * (curr->Y + next->Y);


		courant = courant->next;
	} while (courant != premier);

	courant = premier;
	do {
		myPoint3D* A = courant->source->point;
		myPoint3D* B = courant->next->source->point;
		myPoint3D* C = courant->next->next->source->point;

		myVector3D AB(B->X - A->X, B->Y - A->Y, B->Z - A->Z);
		myVector3D BC(C->X - B->X, C->Y - B->Y, C->Z - B->Z);
		myVector3D cross;
		cross.crossproduct(AB, BC);
		double dot = cross.dX * normaleFace.dX + cross.dY * normaleFace.dY + cross.dZ * normaleFace.dZ;

		if (dot > 0.0) { // Le sommet B est convexe

			bool estUneOreille = true;
			myHalfedge* test = courant->next->next->next;
			while (test != courant) {
				myPoint3D* P = test->source->point;

				myVector3D AP(P->X - A->X, P->Y - A->Y, P->Z - A->Z);
				myVector3D BP(P->X - B->X, P->Y - B->Y, P->Z - B->Z);
				myVector3D CP(P->X - C->X, P->Y - C->Y, P->Z - C->Z);
				myVector3D cross1;
				myVector3D cross2;
				myVector3D cross3;

				myVector3D edge_BC(C->X - B->X, C->Y - B->Y, C->Z - B->Z);
				myVector3D CA(A->X - C->X, A->Y - C->Y, A->Z - C->Z);
				cross1.crossproduct(AB, AP);
				cross2.crossproduct(edge_BC, BP);
				cross3.crossproduct(CA, CP);

				double d1 = cross1.dX * normaleFace.dX + cross1.dY * normaleFace.dY + cross1.dZ * normaleFace.dZ;
				double d2 = cross2.dX * normaleFace.dX + cross2.dY * normaleFace.dY + cross2.dZ * normaleFace.dZ;
				double d3 = cross3.dX * normaleFace.dX + cross3.dY * normaleFace.dY + cross3.dZ * normaleFace.dZ;
				if (d1 >= 0 && d2 >= 0 && d3 >= 0) { // Vérifier si P dans triangle
					estUneOreille = false;
					break;
				}
				test = test->next;
			}
			if (estUneOreille) {
				f->adjacent_halfedge = courant;
				return true;
			}
		}


		courant = courant->next;
	} while (courant != premier);


	f->adjacent_halfedge = premier;
	return true;
}

void myMesh::surfaceRevolution() {
	clear();

	int nombreSlices = 50; // (Résolution de la rotation)
	

	// Définir un profil 2D, modifiable
	vector<myPoint3D> profil;
	profil.push_back(myPoint3D(0.5, -1.0, 0.0));
	profil.push_back(myPoint3D(1.0, -0.5, 0.0));
	profil.push_back(myPoint3D(0.85, 0.0, 0.0));
	profil.push_back(myPoint3D(1.25, 0.5, 0.0));
	profil.push_back(myPoint3D(0.55, 1.0, 0.0));

	int nbPointsProfil = profil.size();

	vector<myVertex*> tableauSommets;
	double pi = 3.14159265358979323846;
	for (int i = 0; i < nbPointsProfil; i++) {
		for (int j = 0; j < nombreSlices; j++) {
			double angle = j * (2.0 * pi / nombreSlices);
			double x_rot = profil[i].X * cos(angle);
			double y_rot = profil[i].Y; // Sert à rien de faire tourner Y
			double z_rot = profil[i].X * sin(angle);

			myPoint3D* p = new myPoint3D(x_rot, y_rot, z_rot);
			myVertex* v = new myVertex();
			v->point = p;

			vertices.push_back(v);
			tableauSommets.push_back(v);
		}
	}


	map<pair<myVertex*, myVertex*>, myHalfedge*> twin_map;
	for (int i = 0; i < nbPointsProfil - 1; i++) {
		for (int j = 0; j < nombreSlices; j++) {
			int j_suivant = (j + 1) % nombreSlices;

			myVertex* v1 = tableauSommets[i * nombreSlices + j]; // 4 coins du quadrilatère 
			myVertex* v2 = tableauSommets[(i + 1) * nombreSlices + j];
			myVertex* v3 = tableauSommets[(i + 1) * nombreSlices + j_suivant];
			myVertex* v4 = tableauSommets[i * nombreSlices + j_suivant];

			myFace* f = new myFace();
			faces.push_back(f);

			myHalfedge* h1 = new myHalfedge(); // v1 -> v2
			myHalfedge* h2 = new myHalfedge(); // v2 -> v3
			myHalfedge* h3 = new myHalfedge(); // v3 -> v4
			myHalfedge* h4 = new myHalfedge(); // v4 -> v1
			halfedges.push_back(h1);
			halfedges.push_back(h2);
			halfedges.push_back(h3);
			halfedges.push_back(h4);

			h1->source = v1;
			h2->source = v2;
			h3->source = v3;
			h4->source = v4;
			if (v1->originof == NULL) {
				v1->originof = h1;
			}
			if (v2->originof == NULL) {
				v2->originof = h2;
			}
			if (v3->originof == NULL) {
				v3->originof = h3;
			}
			if (v4->originof == NULL) {
				v4->originof = h4;
			}
			h1->next = h2; // Connecter la boucle de demi-arrêtes
			h1->prev = h4;
			h2->prev = h1;
			h2->next = h3;
			h3->prev = h2;
			h3->next = h4;
			h4->prev = h3;
			h4->next = h1;
			h1->adjacent_face = f;
			h2->adjacent_face = f;
			h3->adjacent_face = f;
			h4->adjacent_face = f;

			f->adjacent_halfedge = h1;



			twin_map[make_pair(v1, v2)] = h1;
			twin_map[make_pair(v2, v3)] = h2;
			twin_map[make_pair(v3, v4)] = h3;
			twin_map[make_pair(v4, v1)] = h4;
		}
	}

	for (int k = 0; k < halfedges.size(); k++) { // connecter les demi-arrêtes
		myHalfedge* e = halfedges[k];
		myVertex* source = e->source;
		myVertex* destination = e->next->source;
		if (twin_map.find(make_pair(destination, source)) != twin_map.end()) { // si l'arête inverse existe dans la map alors on connecte
			e->twin = twin_map[make_pair(destination, source)];
		}
		else {
			e->twin = NULL; // Bord du maillage
		}
	}

	computeNormals();

}

void myMesh::simplification() {
	triangulate();
	int cibleFaces = faces.size() * 0.9;

	while (faces.size() > cibleFaces) {
		double distanceMin = 9999999.0;
		myHalfedge* arreteCourte = NULL;

		for (int i = 0; i < halfedges.size(); i++) {
			myHalfedge* e = halfedges[i];
			if (e == NULL || e->twin == NULL) {
				continue;
			}
			//double dist = e->source->point->dist(*(e->twin->source->point));
		}
	}


	computeNormals();
}

