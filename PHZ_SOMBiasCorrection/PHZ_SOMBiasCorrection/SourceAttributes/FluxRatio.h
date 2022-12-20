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

#ifndef ATTRIBUTE_FLUXRATIO_H_
#define ATTRIBUTE_FLUXRATIO_H_

#include <memory>
#include <vector>
#include <iterator>

#include "ElementsKernel/Export.h"
#include "ElementsKernel/Exception.h"

#include "SourceCatalog/Attribute.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {


struct RatioErrorPair {
  double ratio;
  double error;
  RatioErrorPair(double set_ratio, double set_error);
  RatioErrorPair(const RatioErrorPair&) = default;
};


class  FluxRatio: public SourceCatalog::Attribute {

public:

  /**
   * Iterator for the photometry flux and error values. See the Photometry_test to see
   * how this can be used to iterate through the flux and error the different filters.
   */
  class RatioConstIterator : public std::iterator<std::forward_iterator_tag,
      const RatioErrorPair> {
  public:
	  RatioConstIterator(const std::vector<std::string>::const_iterator& names_iter,
                            const std::vector<RatioErrorPair>::const_iterator& values_iter);
	  RatioConstIterator& operator++();
    reference operator*();
    bool operator==(const RatioConstIterator& other) const;
    bool operator!=(const RatioConstIterator& other) const;
    const std::string& Name() const;
  private:
    std::vector<std::string>::const_iterator m_names_iter;
    std::vector<RatioErrorPair>::const_iterator m_values_iter;
  };
  typedef RatioConstIterator const_iterator;



  FluxRatio(std::shared_ptr<std::vector<std::string>> filter_name_vector_ptr,
      std::vector<RatioErrorPair> value_vector) :
      m_filter_name_vector_ptr(filter_name_vector_ptr), m_value_vector(
          std::move(value_vector)) {
    if (m_filter_name_vector_ptr == nullptr) {
      throw Elements::Exception() << "Flux Ratio names vector pointer is null";
    }
    // Only check the size, but not the consistency
    if (m_filter_name_vector_ptr->size() != m_value_vector.size()) {
      throw Elements::Exception()
          << "Flux Ratio names vector " +std::to_string(m_filter_name_vector_ptr->size())+
          " has different size than the values vector " +std::to_string( m_value_vector.size());
    }
  }

  /// default destructor
  virtual ~FluxRatio() {
  }

  const_iterator begin() const {
    return const_iterator { m_filter_name_vector_ptr->cbegin(),
        m_value_vector.cbegin() };
  }

  const_iterator end() const {
    return const_iterator { m_filter_name_vector_ptr->cend(),
        m_value_vector.cend() };
  }

  /**
   * @brief
   * Return the size of the FluxRatio map
   */
  std::size_t size() const {
    return m_filter_name_vector_ptr->size();
  }

  /**
   * @brief Return a photometry measurement through the specified filter.
   *  The current implementation of this method is relatively slow as it
   *  is not expected to be used very intensively.
   * @param filter_name
   *  The filter name
   * @return
   *  A pair containing a value and the corresponding error
   */
  std::unique_ptr<RatioErrorPair> find(std::string name) const;

private:

  /// Shared pointer to the common list of filter names
  std::shared_ptr<std::vector<std::string>> m_filter_name_vector_ptr;

  /// The photometry map
  std::vector<RatioErrorPair> m_value_vector;

};


} /* namespace PHZ_SOMBiasCorrection */
} // end of namespace Euclid

#endif /* ATTRIBUTE_FLUXRATIO_H_ */
