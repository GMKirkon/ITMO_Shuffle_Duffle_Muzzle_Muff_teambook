/**
 * Author: Ulf Lundstrom
 * Date: 2009-04-07
 * License: CC0
 * Source: My geometric reasoning
 * Description: Shortest surface distance on a sphere. Angles are in
 *  radians. f is longitude and t is the polar angle from the north pole.
 * Time: O(1)
 * Status: Tested on coincident, antipodal and nearly antipodal points
 */
#pragma once

double sphericalDistance(double f1, double t1,
		double f2, double t2, double radius) {
	// For unit vectors u, v, the central angle is 2 atan2(|u-v|, |u+v|).
	double x = sin(t1)*cos(f1), y = sin(t1)*sin(f1), z = cos(t1);
	double a = sin(t2)*cos(f2), b = sin(t2)*sin(f2), c = cos(t2);
	return radius * (2 * atan2(hypot(x-a, y-b, z-c), hypot(x+a, y+b, z+c)));
}
