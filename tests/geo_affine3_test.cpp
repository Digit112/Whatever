#include "microtest.hpp"

#include <cmath>

#include "../Geometry/geometry.hpp"

using namespace we::geo;

#ifndef USED_TEST_MAIN
#define USED_TEST_MAIN
TEST_MAIN();
#endif

TEST(Affine3_Comparison) {
	ASSERT_TRUE(
		Affine3({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}) ==
		Affine3({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12})
	);
	ASSERT_FALSE(
		Affine3({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}) !=
		Affine3({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12})
	);
	
	ASSERT_TRUE(
		Affine3({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 99}) !=
		Affine3({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12})
	);
	ASSERT_FALSE(
		Affine3({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 99}) ==
		Affine3({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12})
	);
}

TEST(Affine3_Construction) {
	Affine3 col_major({
		1, 2, 3,
		4, 5, 6,
		7, 8, 9,
		10, 11, 12
	}, COL_MAJOR);
	
	Affine3 row_major({
		1, 4, 7, 10,
		2, 5, 8, 11,
		3, 6, 9, 12
	});
	
	ASSERT_EQ(col_major, row_major);
	
	Quaternion quat(Vector3(1, 1, 0).normalized(), std::numbers::pi);
	
	Affine3 rot(quat);
	
	ASSERT_AEQ(rot, Affine3({
		0, 1, 0, 0,
		1, 0, 0, 0,
		0, 0, -1, 0
	}), 0.000001);
	
	Affine3 trsk(
		Vector3(1, 3, 5),
		Quaternion(Vector3(1, 0, 1).normalized(), std::numbers::pi),
		Vector3(-1, 2, 3),
		Vector3(1, -1, -2)
	);
	
	ASSERT_AEQ(trsk, Affine3({
		0,   0, 3, 1,
		0,  -2, 4, 3,
		-1, -1, 1, 5
	}), 0.000001);
}

TEST(Affine3_Vector_Components) {
	Affine3 affine({
		1,  2,  3,  4,
		5,  6,  7,  8,
		9, 10, 11, 12
	});
	
	ASSERT_EQ(affine.x(), Vector3(1, 5, 9));
	ASSERT_EQ(affine.y(), Vector3(2, 6, 10));
	ASSERT_EQ(affine.z(), Vector3(3, 7, 11));
	ASSERT_EQ(affine.offset(), Vector3(4, 8, 12));
}

TEST(Affine3_Matrix_Ops) {
	// Inverse
	Affine3 invertible({
		 0,   5,  16, 6,
		-2, -10, -12, 7,
		 0,   0,   4, 8
	});
	
	Affine3 inverted_affine = invertible.inverted();
	ASSERT_EQ(inverted_affine, Affine3({
		 -1, -0.5,  2.5, -10.5,
		0.2,    0, -0.8,   5.2,
		  0,    0, 0.25,    -2
	}));
}

TEST(Affine3_Arithmetic) {
	// Addition and Subtraction
	Affine3 lhs({0, 12, 24, 36, 48, 60, 72, 84, 96, 108, 120, 132});
	Affine3 rhs({1,  2,  3,  4,  5,  6,  7,  8,  9,  10,  11,  12});
	
	ASSERT_EQ(lhs + rhs, Affine3({
		1, 14, 27, 40, 53, 66, 79, 92, 105, 118, 131, 144
	}));
	
	ASSERT_EQ(lhs - rhs, Affine3({
		-1, 10, 21, 32, 43, 54, 65, 76, 87, 98, 109, 120
	}));
	
	// Matrix Multiplication
	lhs = Affine3({
		 1, 0, 2, 6,
		 3, 4, 3, 1,
		-2, 1, 5, 4
	});
	
	rhs = Affine3({
		-4,  2, -6, 3,
		 1, -1,  7, 2,
		 5,  3,  2, 4
	});
	
	ASSERT_EQ(lhs*rhs, Affine3({
		 6,  8, -2, 17,
		 7, 11, 16, 30,
		34, 10, 29, 20
	}));
}

TEST(Affine3_Scalar_Arithmetic) {
	// l-value variants
	Affine3 proj({
		1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12
	});
	
	ASSERT_EQ(proj * 2, Affine3({
		2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24
	}));
	
	ASSERT_EQ(2 * proj, Affine3({
		2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24
	}));
	
	ASSERT_EQ(proj / 2, Affine3({
		0.5, 1, 1.5, 2, 2.5, 3, 3.5, 4, 4.5, 5, 5.5, 6
	}));
	
	ASSERT_AEQ(36 / proj, Affine3({
		36, 18, 12, 9, 7.2, 6, 36.0/7, 4.5, 4, 3.6, 36.0/11, 3
	}), 0.00001);
	
	// TODO: r-value variants + combination arithmetic
}
