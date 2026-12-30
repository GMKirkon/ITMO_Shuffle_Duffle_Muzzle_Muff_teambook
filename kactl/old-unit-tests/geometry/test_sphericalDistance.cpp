#include "../UnitTest.h"
#include "../../content/geometry/sphericalDistance.h"
#include <fstream>
#include <sstream>

class test_sphericalDistance :
	public UnitTest
{
public:
	test_sphericalDistance() : UnitTest("test_sphericalDistance") { }

	virtual ~test_sphericalDistance() { }

	virtual void run(int subcase) {
		check(sphericalDistance(0,0,0,0,5),0.0,"0");
		check(sphericalDistance(1,2,3,4,0),0.0,"0");
		check(sphericalDistance(0,0,1,0,10),0.0,"0");
		const double pi = acos(-1.0);
		check(abs(sphericalDistance(pi/2, pi/2, 0, pi/2, 10) - 5*pi) < 1e-12, true, "quarter circle");
		double d = sphericalDistance(0.001, 0.709, 0.001-pi, pi-0.709, 1);
		check(abs(d - pi) < 1e-12, true, "antipodes");
		d = sphericalDistance(0, pi/2, pi-1e-9, pi/2, 1);
		check(abs(d - (pi-1e-9)) < 1e-12, true, "near antipodes");
	}

	virtual int getCount() const {
		return 1;
	}
};

KACTL_AUTOREGISTER_TEST(test_sphericalDistance);
