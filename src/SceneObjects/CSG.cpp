#include "CSG.h"

bool CSG::intersectLocal(const ray& r, isect& i) const
{
	if (tree->intersect(r, i)) 
	{
		i.obj = this;
		return true;
	}
	return false;
}

CSGTree* CSGTree::merge(const CSGTree* tree, CSG_OPERATOR op)
{
	CSGNode* newRoot = new CSGNode;
	newRoot->op = op;
	newRoot->left = root;
	newRoot->right = tree->root;
	newRoot->leaf = false;
	root = newRoot;
	return this;
}

bool CSGTree::intersect(const ray& r, isect& i) const
{
	if (!root)
	{
		return false;
	}
	Segments* inters = root->intersectLocal(r);
	SegmentPoint intersectionP;
	bool hasOne = false;
	for (const auto& point : inters->points) {
		if (point.t > RAY_EPSILON)
		{
			hasOne = true;
			intersectionP = point;
			break;
		}
	}
	if (!hasOne) {
		return false;
	}
	//delete inters;
	i.t = intersectionP.t;
	Material* mat = new Material;
	mat->index = 0;
	*mat += intersectionP.mat;
	i.material = mat;
	vec3f dir = r.getDirection();
	vec3f normal = intersectionP.normal;
	if (intersectionP.outwards)
	{
		if (normal * dir > RAY_EPSILON) {
			i.N = normal;
		}
		else {
			i.N = -normal;
		}
	}
	else
	{//normal should be at the opposite direction side with ray
		if (normal * dir > RAY_EPSILON) {
			i.N = -normal;
		}
		else {
			i.N = normal;
		}
	}
	return true;
}

Segments* CSGNode::intersectLocal(const ray& r) const
{
	Segments* result = new Segments();
	if (leaf)
	{
		SegmentPoint pNear, pFar;
		isect i;
		vec3f dir = r.getDirection();
		ray leftRay(r.at(-10000), dir);
		if (!object->intersect(leftRay, i))
		{
			return result;
		}
		pNear.t = -10000 + i.t;
		pNear.normal = i.N;
		pNear.mat = i.getMaterial();
		pNear.outwards = false;  //inside
		ray rightRay(r.at(pNear.t + RAY_EPSILON * 10), dir);
		if (!object->intersect(rightRay, i))
		{
			pFar = pNear;
		}
		else
		{
			pFar.t = i.t + pNear.t + RAY_EPSILON * 10;
			pFar.normal = i.N;
			pFar.mat = i.getMaterial();
		}
		pFar.outwards = true;
		if (pNear.t < pFar.t)
		{
			result->points.push_back(pNear);
			result->points.push_back(pFar);
		}
		else {
			result->points.push_back(pFar);
			result->points.push_back(pNear);
		}
		return result;
	}
	else
	{
		if (!left || !right)
		{ 
			return result; 
		}

		Segments* leftSeg = left->intersectLocal(r);
		if (leftSeg->points.empty() && op != CSG_OPERATOR::CSG_UNION) {
			return leftSeg;
		}
		Segments* rightSeg = right->intersectLocal(r);
		if (rightSeg->points.empty() && op == CSG_OPERATOR::CSG_INTERSECT) {
			return rightSeg;
		}
		leftSeg->merge(*rightSeg, op);
		//delete rightSeg;
		return leftSeg;
	}
}

Segments& Segments::merge(const Segments& segments, CSG_OPERATOR op) {
	vector<SegmentPoint> points2(segments.points);
	vector<LineSegment> segs;
	SegmentPoint L, R;
	auto iter1 = points.begin();
	auto iter2 = points2.begin();
	if (points.empty()) {
		points = points2;
		return *this;
	}
	if (points2.empty()) {
		return *this;
	}

	switch (op)
	{
	case CSG_OPERATOR::CSG_INTERSECT:
	{
		/*
		vector<SegmentPoint>interval;
		SegmentPoint start1, start2, end1, end2;
		start1 = *iter1;
		iter1++;
		end1 = *iter1;
		iter1++;
		start2 = *iter2;
		iter2++;
		end2 = *iter2;
		iter2++;
		while (iter1 != points.end() && iter2 != pPoints.end()) {
			if (isnan(start1.t) || isnan(end1.t)) {
				start1 = *iter1;
				iter1++;
				end1 = *iter1;
				iter1++;
				continue;
			}
			if (isnan(start2.t) || isnan(end2.t)) {
				start2 = *iter2;
				iter2++;
				end2 = *iter2;
				iter2++;
				continue;
			}
			if (end1.t < start2.t) {
				start1 = *iter1;
				iter1++;
				end1 = *iter1;
				iter1++;
			}
			else if (end2.t < start1.t) {
				start2 = *iter2;
				iter2++;
				end2 = *iter2;
				iter2++;
			}
			else if (start1.t < start2.t && start2.t < end1.t && end1.t < end2.t) {
				interval.push_back(start2);
				interval.push_back(end1);
				start1 = *iter1;
				iter1++;
				end1 = *iter1;
				iter1++;
			}
			else if (start1.t < start2.t && end2.t < end1.t) {
				interval.push_back(start2);
				interval.push_back(end2);
				start2 = *iter2;
				iter2++;
				end2 = *iter2;
				iter2++;
			}
			else if (start2.t < start1.t && end1.t < end2.t) {
				interval.push_back(start1);
				interval.push_back(end1);
				start1 = *iter1;
				iter1++;
				end1 = *iter1;
				iter1++;
			}
			else if (start2.t < start1.t && start1.t < end2.t && end2.t < end1.t) {
				interval.push_back(start1);
				interval.push_back(end2);
				start2 = *iter2;
				iter2++;
				end2 = *iter2;
				iter2++;
			}
		}

		points = interval;
		return *this;
		*/
		
		while (iter1 != points.end() && iter2 != points2.end()) {
			if (iter1->t < iter2->t) {
				L = *iter1;
				++iter1;
				R = *iter1;
				++iter1;
				segs.emplace_back(L, R);
			}
			else {
				L = *iter2;
				++iter2;
				R = *iter2;
				++iter2;
				segs.emplace_back(L, R);
			}
		}
		while (iter1 != points.end()) {
			L = *iter1;
			++iter1;
			R = *iter1;
			++iter1;
			segs.emplace_back(L, R);
		}
		while (iter2 != points2.end()) {
			L = *iter2;
			++iter2;
			R = *iter2;
			++iter2;
			segs.emplace_back(L, R);
		}
		points.clear();
		L = segs[0].L, R = segs[0].R;
		segs.erase(segs.begin());
		for (const auto& seg : segs) {
			if (seg.L.t > R.t) {
				L = seg.L;
				R = seg.R;
			}
			else if (seg.R.t < R.t) {
				points.push_back(seg.L);
				points.push_back(seg.R);
			}
			else {
				points.push_back(seg.L);
				points.push_back(R);
				L = seg.L;
				R = seg.R;
			}
		}
		return *this;
		
	}
	break;
	case CSG_OPERATOR::CSG_UNION:
	{
		size_t sizeSum = points.size() + points2.size();
		while (iter1 != points.end() && iter2 != points2.end()) {
			if (iter1->t < iter2->t) {
				L = *iter1;
				++iter1;
				R = *iter1;
				++iter1;
				segs.emplace_back(L, R);
			}
			else {
				L = *iter2;
				++iter2;
				R = *iter2;
				++iter2;
				segs.emplace_back(L, R);
			}
		}
		while (iter1 != points.end()) {
			L = *iter1;
			++iter1;
			R = *iter1;
			++iter1;
			segs.emplace_back(L, R);
		}
		while (iter2 != points2.end()) {
			L = *iter2;
			++iter2;
			R = *iter2;
			++iter2;
			segs.emplace_back(L, R);
		}
		points.clear();
		size_t cnt = 0;
		vector<LineSegment> ans;
		ans.resize(sizeSum);
		double rightMost = -1;
		ans[cnt].L = segs[0].L;
		for (const auto& seg : segs) {
			if (seg.L.t > rightMost) {
				rightMost = seg.R.t;
				++cnt;
				ans[cnt].L = seg.L;
				ans[cnt].R = seg.R;
			}
			if (seg.R.t > rightMost) {
				rightMost = seg.R.t;
				ans[cnt].R = seg.R;
			}
		}
		ans.resize(cnt + 1);
		for (const auto& seg : ans) {
			points.push_back(seg.L);
			points.push_back(seg.R);
		}
		return *this;
	}
	break;
	case CSG_OPERATOR::CSG_MINUS:
	{
		vector<LineSegment>segs2;
		while (iter1 != points.end()) {
			L = *iter1;
			++iter1;
			R = *iter1;
			++iter1;
			segs.emplace_back(L, R);
		}
		while (iter2 != points2.end()) {
			L = *iter2;
			++iter2;
			R = *iter2;
			++iter2;
			segs2.emplace_back(L, R);
		}
		points.clear();
		auto iter1 = segs.begin();
		auto iter2 = segs2.begin();
		while (iter1 != segs.end() && iter2 != segs2.end()) {
			if (iter1->L.t > iter2->R.t) {
				iter2++;
			}
			else if (iter2->L.t < iter1->L.t && iter2->R.t < iter1->R.t) {
				iter1->L.t = iter2->R.t;
				iter2++;
			}
			else if (iter2->L.t < iter1->L.t && iter2->R.t>iter1->R.t) {
				iter1++;
			}
			else if (iter1->R.t < iter2->L.t) {
				points.push_back(iter1->L);
				points.push_back(iter1->R);
				iter1++;
			}
			else if (iter1->L.t < iter2->L.t && iter2->L.t < iter1->R.t && iter1->R.t < iter2->R.t) {
				points.push_back(iter1->L);
				SegmentPoint tmp = iter2->L;
				tmp.outwards = true;
				points.push_back(tmp);
				iter1++;
			}
			else if (iter1->L.t<iter2->L.t && iter1->R.t>iter2->R.t) {
				points.push_back(iter1->L);
				SegmentPoint tmp = iter2->L;
				tmp.outwards = true;
				points.push_back(tmp);
				iter1->L.t = iter2->R.t;
				iter2++;
			}
		}
		return *this;
	}
	break;
	}
}
