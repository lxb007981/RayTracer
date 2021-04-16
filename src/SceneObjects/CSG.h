#ifndef __CSG_H__
#define __CSG_H__
#include "../scene/scene.h"
#include <vector>

enum class CSG_OPERATOR {
	CSG_INTERSECT,
	CSG_UNION,
	CSG_MINUS
};

class SegmentPoint {
public:
	double t;
	vec3f normal;
	Material mat;
	bool outwards; //outsidewards
};

class LineSegment {
public:
	SegmentPoint L;
	SegmentPoint R;
	LineSegment() {}
	LineSegment(const SegmentPoint& L, const SegmentPoint& R)
		:L(L), R(R){}
};

class Segments {
public:
	Segments() : points() {}
	Segments& merge(const Segments& pSegments, CSG_OPERATOR op);
	std::vector<SegmentPoint> points;
};

class CSGNode
{
public:
	CSGNode() : left(NULL), right(NULL), object(NULL), op(CSG_OPERATOR::CSG_UNION), leaf(false) {}
	Segments* intersectLocal(const ray& r) const;
	CSGNode* left;
	CSGNode* right;
	Geometry* object;
	CSG_OPERATOR op;
	bool leaf;
};

class CSGTree {
public:
	CSGTree() :root(NULL) {}
	CSGTree(CSGNode* node) : root(node) {}
	CSGTree* merge(const CSGTree* tree, CSG_OPERATOR op);
	bool intersect(const ray& r, isect& i) const;
	CSGNode* root;
};

class CSG
	: public MaterialSceneObject
{
public:
	CSG(Scene* scene, Material* mat, CSGTree* tr)
		: MaterialSceneObject(scene, mat), tree(tr)
	{}

	virtual bool intersectLocal(const ray& r, isect& i) const override;
	virtual bool hasBoundingBoxCapability() const { return false; }

private:
	CSGTree* tree;
};
#endif // __CSG_H__