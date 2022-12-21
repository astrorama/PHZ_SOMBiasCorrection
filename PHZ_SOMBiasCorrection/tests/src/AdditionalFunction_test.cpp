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
 * @file tests/src/Color_test.cpp
 * @date 14/06/2018
 * @author dubathf
 */

#include <boost/test/unit_test.hpp>
#include <memory>
#include <string>
#include <vector>

#include "ElementsKernel/Exception.h"
#include "GridContainer/GridContainer.h"
#include "PHZ_SOMBiasCorrection/AdditionalFunc.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/Feature.h"
#include "SourceCatalog/Source.h"
#include "SourceCatalog/SourceAttributes/Pdf.h"
#include "SourceCatalog/SourceAttributes/SpectroscopicRedshift.h"

using namespace Euclid::PHZ_SOMBiasCorrection;

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_SUITE(AdditionalFunc_test)

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_CASE(powerDecay_test) {
  auto pwd = powerDecay(3.0);
  BOOST_CHECK_CLOSE(3.0, pwd(10, 10), 0.01);
  BOOST_CHECK_CLOSE(1.7320508, pwd(5, 10), 0.01);
}

BOOST_AUTO_TEST_CASE(WeightFunctor_test) {
  auto wf = WeightFunctor{};
  std::vector<double> weights{1.0, 2.0, 3.0, 4.0};
  auto output = wf(weights);
  BOOST_CHECK(output.size() == 4);
  BOOST_CHECK_CLOSE(output[0], 1.0, 0.01);
  BOOST_CHECK_CLOSE(output[1], 2.0, 0.01);
  BOOST_CHECK_CLOSE(output[2], 3.0, 0.01);
  BOOST_CHECK_CLOSE(output[3], 4.0, 0.01);
}

BOOST_AUTO_TEST_CASE(SourceWeightFunctor_test) {
  // Given
  FeatureErrorPair testpair_1{21, 33};
  FeatureErrorPair testpair_2{31, 43};
  FeatureErrorPair testpair_3{41, 53};
  std::vector<FeatureErrorPair> color_vector{testpair_1, testpair_2, testpair_3};
  std::shared_ptr<std::vector<std::string>> filter_name_vector_ptr{
      new std::vector<std::string>{"Filter_1", "Filter_2", "Filter_3"}};

  std::shared_ptr<Euclid::SourceCatalog::Attribute> feature_ptr{
      new Feature{filter_name_vector_ptr, color_vector}};
  std::vector<std::shared_ptr<Euclid::SourceCatalog::Attribute>>
      attribute_vector_1{feature_ptr};
  Euclid::SourceCatalog::Source::id_type expected_source_id_1 = 1273684;

  Euclid::SourceCatalog::Source source_1{expected_source_id_1,
                                         attribute_vector_1};
  auto wf = SourceWeightFunctor{};

  // When
  auto result = wf(source_1);

  // Then
  BOOST_CHECK(result.size() == 3);
  BOOST_CHECK_CLOSE(result[0], 21, 0.01);
  BOOST_CHECK_CLOSE(result[1], 31, 0.01);
  BOOST_CHECK_CLOSE(result[2], 41, 0.01);
}

BOOST_AUTO_TEST_CASE(SourceErrorFunctor_test) {
  // Given
  FeatureErrorPair testpair_1{21, 33};
  FeatureErrorPair testpair_2{31, 43};
  FeatureErrorPair testpair_3{41, 53};
  std::vector<FeatureErrorPair> color_vector{testpair_1, testpair_2, testpair_3};
  std::shared_ptr<std::vector<std::string>> filter_name_vector_ptr{
      new std::vector<std::string>{"Filter_1", "Filter_2", "Filter_3"}};

  std::shared_ptr<Euclid::SourceCatalog::Attribute> feature_ptr{
      new Feature{filter_name_vector_ptr, color_vector}};
  std::vector<std::shared_ptr<Euclid::SourceCatalog::Attribute>>
      attribute_vector_1{feature_ptr};
  Euclid::SourceCatalog::Source::id_type expected_source_id_1 = 1273684;

  Euclid::SourceCatalog::Source source_1{expected_source_id_1,
                                         attribute_vector_1};
  auto wf = SourceErrorFunctor{};

  // When
  auto result = wf(source_1);

  // Then
  BOOST_CHECK(result.size() == 3);
  BOOST_CHECK_CLOSE(result[0], 33, 0.01);
  BOOST_CHECK_CLOSE(result[1], 43, 0.01);
  BOOST_CHECK_CLOSE(result[2], 53, 0.01);
}

BOOST_AUTO_TEST_CASE(specZAdder_test) {
  // Given
  std::shared_ptr<Euclid::SourceCatalog::Attribute> spec_redshift_ptr{
      new Euclid::SourceCatalog::SpectroscopicRedshift{2.0, 0.1}};

  std::vector<std::shared_ptr<Euclid::SourceCatalog::Attribute>>
      attribute_vector_1{spec_redshift_ptr};

  Euclid::SourceCatalog::Source::id_type expected_source_id_1 = 1273684;

  Euclid::SourceCatalog::Source source_1{expected_source_id_1,
                                         attribute_vector_1};

  std::pair<double, double> cell = std::make_pair(0.0, 0.0);

  // When
  specZAdder(cell, source_1);

  // Then
  BOOST_CHECK_CLOSE(cell.first, 2.0, 0.01);
  BOOST_CHECK_CLOSE(cell.second, 1.0, 0.01);
}

BOOST_AUTO_TEST_CASE(adder_test) {
  // Given
  typedef Euclid::GridContainer::GridContainer<std::vector<double>, double>
      GridContainerType;
  typedef Euclid::GridContainer::GridAxis<double> DoubleAxis;
  DoubleAxis axis1{"Z", {0.0, 1.5, 3.0}};

  GridContainerType pdz{axis1};
  double value = 1.0;
  for (auto& cell : pdz) {
    cell = value;
    value += 1.0;
  }

  std::map<std::string, GridContainerType> pdfs{};
  pdfs.insert(std::make_pair("PDZ", std::move(pdz)));

  std::shared_ptr<Euclid::SourceCatalog::Attribute> pdf_ptr{
      new Euclid::SourceCatalog::Pdf<double>{std::move(pdfs)}};

  std::vector<std::shared_ptr<Euclid::SourceCatalog::Attribute>>
      attribute_vector_1{pdf_ptr};
  Euclid::SourceCatalog::Source::id_type expected_source_id_1 = 1273684;

  Euclid::SourceCatalog::Source source_1{expected_source_id_1,
                                         attribute_vector_1};

  std::vector<double> cell{0.0, 0.0, 0.0};

  // When
  adder(cell, source_1);

  // Then
  BOOST_CHECK_CLOSE(cell[0], 1.0, 0.01);
  BOOST_CHECK_CLOSE(cell[1], 2.0, 0.01);
  BOOST_CHECK_CLOSE(cell[2], 3.0, 0.01);
}

BOOST_AUTO_TEST_SUITE_END()
