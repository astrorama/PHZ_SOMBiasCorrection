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

#include "PHZ_SOMBiasCorrection/SourceAttributes/FluxRatio.h"

using namespace std;

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

RatioErrorPair::RatioErrorPair(double set_ratio, double set_error) : ratio{set_ratio}, error{set_error} {}

FluxRatio::RatioConstIterator::RatioConstIterator(const std::vector<string>::const_iterator&         names_iter,
                                              const std::vector<RatioErrorPair>::const_iterator& values_iter)
    : m_names_iter{names_iter}, m_values_iter{values_iter} {}

auto FluxRatio::RatioConstIterator::operator++() -> const_iterator& {
  ++m_names_iter;
  ++m_values_iter;
  return *this;
}

auto FluxRatio::RatioConstIterator::operator*() -> reference {
  return *m_values_iter;
}

bool FluxRatio::RatioConstIterator::operator==(const const_iterator& other) const {
  return m_names_iter == other.m_names_iter;
}

bool FluxRatio::RatioConstIterator::operator!=(const const_iterator& other) const {
  return m_names_iter != other.m_names_iter;
}

const string& FluxRatio::RatioConstIterator::Name() const {
  return *m_names_iter;
}

//-----------------------------------------------------------------------------

unique_ptr<RatioErrorPair> FluxRatio::find(string name) const {
  unique_ptr<RatioErrorPair> found_ptr{};
  auto                       name_iter  = m_filter_name_vector_ptr->begin();
  auto                       ratio_iter = m_value_vector.begin();
  while (name_iter != m_filter_name_vector_ptr->end()) {
    if (*name_iter == name) {
      break;
    }
    ++name_iter;
    ++ratio_iter;
  }
  if (name_iter != m_filter_name_vector_ptr->end()) {
    found_ptr = unique_ptr<RatioErrorPair>{new RatioErrorPair{*ratio_iter}};
  }

  return found_ptr;
}

}  // namespace PHZ_SOMBiasCorrection
}  // end of namespace Euclid
