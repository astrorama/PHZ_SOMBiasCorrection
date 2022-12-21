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

#include "PHZ_SOMBiasCorrection/SourceAttributes/Feature.h"

using namespace std;

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

FeatureErrorPair::FeatureErrorPair(double set_feature, double set_error) : feature{set_feature}, error{set_error} {}

Feature::FeatureConstIterator::FeatureConstIterator(const std::vector<string>::const_iterator&         names_iter,
                                              const std::vector<FeatureErrorPair>::const_iterator& values_iter)
    : m_names_iter{names_iter}, m_values_iter{values_iter} {}

auto Feature::FeatureConstIterator::operator++() -> const_iterator& {
  ++m_names_iter;
  ++m_values_iter;
  return *this;
}

auto Feature::FeatureConstIterator::operator*() -> reference {
  return *m_values_iter;
}

bool Feature::FeatureConstIterator::operator==(const const_iterator& other) const {
  return m_names_iter == other.m_names_iter;
}

bool Feature::FeatureConstIterator::operator!=(const const_iterator& other) const {
  return m_names_iter != other.m_names_iter;
}

const string& Feature::FeatureConstIterator::Name() const {
  return *m_names_iter;
}

//-----------------------------------------------------------------------------

unique_ptr<FeatureErrorPair> Feature::find(string name) const {
  unique_ptr<FeatureErrorPair> found_ptr{};
  auto                       name_iter  = m_filter_name_vector_ptr->begin();
  auto                       color_iter = m_value_vector.begin();
  while (name_iter != m_filter_name_vector_ptr->end()) {
    if (*name_iter == name) {
      break;
    }
    ++name_iter;
    ++color_iter;
  }
  if (name_iter != m_filter_name_vector_ptr->end()) {
    found_ptr = unique_ptr<FeatureErrorPair>{new FeatureErrorPair{*color_iter}};
  }

  return found_ptr;
}

}  // namespace PHZ_SOMBiasCorrection
}  // end of namespace Euclid
