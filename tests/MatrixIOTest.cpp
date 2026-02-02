#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include <Eigen/Dense>
#include <fstream>
#include <string>

#include "matrixIO.hpp"

BOOST_AUTO_TEST_SUITE(MatrixIOTests)

BOOST_AUTO_TEST_CASE(OpenDataReadsCSV)
{
  const std::string filename = "opendata_test.csv";
  const int         size     = 2;

  // create a simple 2x2 CSV file
  {
    std::ofstream ofs(filename);
    BOOST_REQUIRE(ofs.is_open());
    ofs << "1,2\n";
    ofs << "3,4\n";
  }

  Eigen::MatrixXd result = matrixIO::openData(filename, size);

  BOOST_CHECK_EQUAL(result.rows(), size);
  BOOST_CHECK_EQUAL(result.cols(), size);

  BOOST_CHECK_EQUAL(result(0, 0), 1);
  BOOST_CHECK_EQUAL(result(0, 1), 2);
  BOOST_CHECK_EQUAL(result(1, 0), 3);
  BOOST_CHECK_EQUAL(result(1, 1), 4);

  std::remove(filename.c_str());
}

BOOST_AUTO_TEST_SUITE_END()
