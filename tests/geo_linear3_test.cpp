#include "microtest.hpp"

#include <cmath>

#include "../Geometry/geometry.hpp"

using namespace we::geo;

#ifndef USED_TEST_MAIN
#define USED_TEST_MAIN
TEST_MAIN();
#endif

TEST(Linear3_Comparison) {
	ASSERT_TRUE(
		Linear3({1, 2, 3, 4, 5, 6, 7, 8, 9}) ==
		Linear3({1, 2, 3, 4, 5, 6, 7, 8, 9})
	);
	ASSERT_FALSE(
		Linear3({1, 2, 3, 4, 5, 6, 7, 8, 9}) !=
		Linear3({1, 2, 3, 4, 5, 6, 7, 8, 9})
	);
	
	ASSERT_TRUE(
		Linear3({1, 2, 3, 4, 5, 6, 7, 8, 0}) !=
		Linear3({1, 2, 3, 4, 5, 6, 7, 8, 9})
	);
	ASSERT_FALSE(
		Linear3({1, 2, 3, 4, 5, 6, 7, 8, 0}) ==
		Linear3({1, 2, 3, 4, 5, 6, 7, 8, 9})
	);
}

TEST(Linear3_Construction) {
	Linear3 col_major({
		1, 2, 3,
		4, 5, 6,
		7, 8, 9
	}, COL_MAJOR);
	
	Linear3 row_major({
		1, 4, 7,
		2, 5, 8,
		3, 6, 9
	});
	
	ASSERT_EQ(col_major, row_major);
	
	Quaternion quat(Vector3(1, 1, 0).normalized(), std::numbers::pi);
	
	Linear3 rot(quat);
	
	ASSERT_AEQ(rot, Linear3({
		0, 1, 0,
		1, 0, 0,
		0, 0, -1
	}), 0.000001);
}

TEST(Linear3_Vector_Components) {
	Linear3 linear({
		1, 2, 3,
		4, 5, 6,
		7, 8, 9
	});
	
	ASSERT_EQ(linear.x(), Vector3(1, 4, 7));
	ASSERT_EQ(linear.y(), Vector3(2, 5, 8));
	ASSERT_EQ(linear.z(), Vector3(3, 6, 9));
}

TEST(Linear3_Matrix_Ops) {
	// Transposition
	Linear3 transposeable({
		1, 2, 3,
		4, 5, 6,
		7, 8, 9
	});
	
	ASSERT_EQ(transposeable.transposed(), Linear3({
		1, 4, 7,
		2, 5, 8,
		3, 6, 9
	}));
	
	transposeable.transpose();
	
	ASSERT_EQ(transposeable, Linear3({
		1, 4, 7,
		2, 5, 8,
		3, 6, 9
	}));
	
	// Determinant.
	ASSERT_EQ(230, Linear3({
		 1,  5, 7,
		-2,  5, 6,
		-3, -4, 9
	}).determinant());
	
	// Inverse
	Linear3 invertible({
		 0,   5,  16,
		-2, -10, -12,
		 0,   0,   4
	});
	
	ASSERT_EQ(invertible.inverted(), Linear3({
		 -1, -0.5,  2.5,
		0.2,    0, -0.8,
		  0,    0, 0.25
	}));
	
	// Orthogonality tests
	ASSERT_TRUE(Linear3::IDENTITY.is_orthogonal());
	ASSERT_TRUE(Linear3::IDENTITY.is_orthonormal());
	
	Linear3 oblique({
		1, -1, 0,
		1,  1, 0,
		0,  0, 1
	});
	
	ASSERT_TRUE(oblique.is_orthogonal());
	ASSERT_FALSE(oblique.is_orthonormal());
	
	Linear3 rot(Quaternion(Vector3(1, 1, 1).normalized(), std::numbers::pi * 3 / 2));
	
	ASSERT_TRUE(rot.is_orthogonal());
	ASSERT_TRUE(rot.is_orthonormal());
}

TEST(Linear3_Arithmetic) {
	// Addition and Subtraction
	Linear3 lhs({0, 10, 20, 30, 40, 50, 60, 70, 80});
	Linear3 rhs({1,  2,  3,  4,  5,  6,  7,  8,  9});
	
	ASSERT_EQ(lhs + rhs, Linear3({
		1, 12, 23, 34, 45, 56, 67, 78, 89
	}));
	
	ASSERT_EQ(lhs - rhs, Linear3({
		-1, 8, 17, 26, 35, 44, 53, 62, 71
	}));
	
	// Matrix Multiplication
	lhs = Linear3({
		 1, 0, 2,
		 3, 4, 3,
		-2, 1, 5
	});
	
	rhs = Linear3({
		-4,  2, -6,
		 1, -1,  7,
		 5,  3,  2
	});
	
	ASSERT_EQ(lhs*rhs, Linear3({
		 6,  8, -2,
		 7, 11, 16,
		34, 10, 29
	}));
}

TEST(Linear3_Scalar_Arithmetic) {
	// l-value variants
	Linear3 proj({
		1, 2, 3, 4, 5, 6, 7, 8, 9
	});
	
	ASSERT_EQ(proj * 2, Linear3({
		2, 4, 6, 8, 10, 12, 14, 16, 18
	}));
	
	ASSERT_EQ(2 * proj, Linear3({
		2, 4, 6, 8, 10, 12, 14, 16, 18
	}));
	
	ASSERT_EQ(proj / 2, Linear3({
		0.5, 1, 1.5, 2, 2.5, 3, 3.5, 4, 4.5
	}));
	
	ASSERT_AEQ(36 / proj, Linear3({
		36, 18, 12, 9, 7.2, 6, 36.0/7, 4.5, 4
	}), 0.00001);
	
	// TODO: r-value variants + combination arithmetic
}
