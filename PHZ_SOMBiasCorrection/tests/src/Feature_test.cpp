/*
 * Copyright (C) 2012-2020 Euclid Science Ground Segment
 *
 * This library is free software; you can redistribute it and/or modify it under
 * the terms of the GNU Lesser General Public License as published by the Free
 * Software Foundation; either version 3.0 of the License, or (at your option)
 * any later version.
 *
 * This library is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
 * details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this library; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
 */

/**
 * @file tests/src/Feature_test.cpp
 * @date 14/06/2018
 * @author dubathf
 */

#include <boost/test/unit_test.hpp>
#include <memory>
#include <string>
#include <vector>
#include "ElementsKernel/Exception.h"


#include "PHZ_SOMBiasCorrection/SourceAttributes/Feature.h"

using namespace Euclid::PHZ_SOMBiasCorrection;

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_SUITE (PdzCatalogConfig_test)

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_CASE( featurePair_test ) {

  FeatureErrorPair testpair{21,33};
  BOOST_CHECK_CLOSE(21,testpair.feature,0.01);
  BOOST_CHECK_CLOSE(33,testpair.error,0.01);

  FeatureErrorPair otherTestPair{testpair};
  BOOST_CHECK_CLOSE(21,otherTestPair.feature,0.01);
  BOOST_CHECK_CLOSE(33,otherTestPair.error,0.01);

}

//-----------------------------------------------------------------------------
BOOST_AUTO_TEST_CASE( featureConstructor_test ) {
 // Nominal case
  FeatureErrorPair testpair_1{21,33};
  FeatureErrorPair testpair_2{31,43};
  FeatureErrorPair testpair_3{41,53};
  std::vector<FeatureErrorPair> feature_vector{testpair_1,testpair_2,testpair_3};

  std::shared_ptr<std::vector<std::string>> filter_name_vector_ptr {
       new std::vector<std::string> { "Filter_1", "Filter_2","Filter_3" } };
  BOOST_CHECK_NO_THROW(Feature(filter_name_vector_ptr,feature_vector));

  // too few  filters
  FeatureErrorPair testpair_4{51,63};
  std::vector<FeatureErrorPair> feature_vector_2{testpair_1,testpair_2,testpair_3,testpair_4};
  BOOST_CHECK_THROW(Feature(filter_name_vector_ptr, feature_vector_2), Elements::Exception);

  try{
        Feature(filter_name_vector_ptr, feature_vector_2);
    } catch (Elements::Exception& ex) {
      BOOST_CHECK(ex.what() == "Feature names vector " +std::to_string(filter_name_vector_ptr->size())+
          " has different size than the values vector " +std::to_string( feature_vector_2.size()));
    }

  //nullptr case
  BOOST_CHECK_THROW(Feature(nullptr, feature_vector), Elements::Exception);


}

BOOST_AUTO_TEST_CASE( iterator_test ) {
   FeatureErrorPair testpair_1{21,33};
   FeatureErrorPair testpair_2{31,43};
   FeatureErrorPair testpair_3{41,53};
   std::vector<FeatureErrorPair> feature_vector{testpair_1,testpair_2,testpair_3};

   std::shared_ptr<std::vector<std::string>> filter_name_vector_ptr {
        new std::vector<std::string> { "Filter_1", "Filter_2","Filter_3" } };
   Feature test_feature{filter_name_vector_ptr,feature_vector};

   BOOST_CHECK_EQUAL(test_feature.size(),3);
   auto iter = test_feature.begin();
   BOOST_CHECK(iter==test_feature.begin());
   BOOST_CHECK_EQUAL(iter.Name(),"Filter_1");
   BOOST_CHECK_CLOSE((*iter).feature,21,0.01);
   BOOST_CHECK_CLOSE((*iter).error,33,0.01);
   ++iter;
   BOOST_CHECK_EQUAL(iter.Name(),"Filter_2");
   BOOST_CHECK_CLOSE((*iter).feature,31,0.01);
   BOOST_CHECK_CLOSE((*iter).error,43,0.01);
   BOOST_CHECK(iter!=test_feature.begin());
   ++iter;
   BOOST_CHECK(iter!=test_feature.end());
   ++iter;
   BOOST_CHECK(iter == test_feature.end());


}

BOOST_AUTO_TEST_CASE( find_test ) {
   FeatureErrorPair testpair_1{21,33};
   FeatureErrorPair testpair_2{31,43};
   FeatureErrorPair testpair_3{41,53};
   std::vector<FeatureErrorPair> feature_vector{testpair_1,testpair_2,testpair_3};

   std::shared_ptr<std::vector<std::string>> filter_name_vector_ptr {
        new std::vector<std::string> { "Filter_1", "Filter_2","Filter_3" } };
   Feature test_feature{filter_name_vector_ptr,feature_vector};
   auto pair_ptr=test_feature.find("Filter_2");
   BOOST_CHECK_CLOSE(pair_ptr->feature,31,0.01);
   BOOST_CHECK_CLOSE(pair_ptr->error,43,0.01);
   auto pair_ptr_null=test_feature.find("Filter_100");
   BOOST_CHECK(pair_ptr_null==nullptr);


}

BOOST_AUTO_TEST_SUITE_END ()


