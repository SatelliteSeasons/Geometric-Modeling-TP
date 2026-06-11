# Geometric Modeling

| Fonctionnalité à implémenter |
|---|---|
| `readFile` | FAIT |
| `compute normals` | FAIT |
| `Silhouette` | FAIT |
| `Triangulation` — faces convexes | FAIT |
| `Triangulation` — faces concaves | FAIT |
| `Triangulation` — polygones avec trous | Non |
| `Tests structure half-edge` | FAIT |
| `Surface of revolution` | FAIT |
| `Mesh simplification` | Non |
| `Catmull-Clark subdivision` | Non |

---

### ReadFile
* Parsing .obj, construction de la structure half-edge avec jumelage des twins via une map.

![ReadFile](Screenshot/readfile.png)

---

### Compute Normals
* Méthode : Pour les faces, setNormal fait un produit vectoriel avec prev, current et next.
  * Pour les sommets, j'ai fait une boucle do...while qui tourne autour du sommet via e = e->twin->next en partant de originof. On additionne la normale de chaque adjacent_face dans le vecteur du sommet, puis on divise par le nombre de face i pour faire la moyenne.

![normal](Screenshot/normal.png)

---

### Silhouette

* Méthode : On boucle sur le vecteur halfedges.Et pour chaque arrête, on calcule son milieu (midX, midY, midZ) pour tracer un vecteur q allant de la caméra (camera_eye) vers l'arrête. On fait le produit scalaire entre q et la normale de la face actuelle (n1), puis avec la normale de la face jumelle (n2). Si n1 * n2 < 0, alors c'est une arrête de silhouette, on pousse les indices dans silhouette_edges.

![Silhouette](Screenshot/silhouette.png)
![Silhouette2](Screenshot/silhouette2.png)

---

### Triangulation

### Face convexe et concave
* Méthode : Division du problème en deux fonctions. 
  * triangulate(f) : cherche une oreille : elle calcule d'avance la normale globale normaleFace. Elle cherche un sommet convexe avec dot > 0.0. Si c'est convexe, une boucle while avec le pointeur test vérifie si un point P est dans le triangle. Si le triangle est vide, estUneOreille passe à true et on met a jour f->adjacent_halfedge = courant.
  * triangulate() lui s'occupe de la topologie : tant que la fonction d'avant trouve une oreille, on crée diagonal, diagonalTwin et newTriangle et on recable proprement tous les pointeur next et prev pour séparer le triangle du reste de la face.

![TriangulateConvexe](Screenshot/TriangulateConvexe.png)
![TriangulateConcave](Screenshot/TriangulateConcave.png)


#### Polygones avec trous
Non implémenté.

---

### Tests structure Half-Edge
La structure Half-Edge est utilisé et testée tout au long du TP

---

### Surface of Revolution
* Méthode : On prend un tableau de points profil en 2D et on le fait tourner autour de l'axe Y selon le nombre de tranches nombreSlices avec des cos et sin. Les sommets sont stockés dans tableauSommets. Pour créer les faces, on génère des quad à 4 demi-arêtes (h1 à h4). Pour les fermer proprement sans trou, on réutilise la logique de twin_map comme dans le readFile pour lier les blocs entre eux.

![Suuface of revolution](Screenshot/SurfaceRevolution.png)

---

### Mesh Simplification (shortest edge collapse)
Non implémentée par manque de temps

---

### Catmull-Clark Subdivision
Non implémentée par manque de temps

---

## Notes

Ce projet a été effectué avec une utilisation ponctuelle de l'IA sur le débogage, comprendre les crashs, identifier les erreurs de logique, et des conseiles.

Une partie de la réflexion sur des méthodes a également été fait avec l'aide et la coopération d'un camarade de classe.