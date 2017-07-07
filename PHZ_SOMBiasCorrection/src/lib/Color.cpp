
#include "PHZ_SOMBiasCorrection/SourceAttributes/Color.h"

using namespace std;

namespace Euclid {
namespace PHZ_SOMBiasCorrection {


ColorErrorPair::ColorErrorPair(double color, double error):color{color},error{error}{}

Color::ColorConstIterator::ColorConstIterator(
                        const std::vector<string>::const_iterator& names_iter,
                        const std::vector<ColorErrorPair>::const_iterator& values_iter)
                : m_names_iter{names_iter}, m_values_iter{values_iter} { }

auto Color::ColorConstIterator::operator ++() -> const_iterator& {
  ++m_names_iter;
  ++m_values_iter;
  return *this;
}

auto Color::ColorConstIterator::operator *() -> reference {
  return *m_values_iter;
}

bool Color::ColorConstIterator::operator ==(const const_iterator& other) const {
  return m_names_iter == other.m_names_iter;
}

bool Color::ColorConstIterator::operator !=(const const_iterator& other) const {
  return m_names_iter != other.m_names_iter;
}

const string& Color::ColorConstIterator::Name() const {
  return *m_names_iter;
}

//-----------------------------------------------------------------------------

unique_ptr<ColorErrorPair> Color::find(string name) const
{

  unique_ptr<ColorErrorPair> found_ptr {};
  auto name_iter = m_filter_name_vector_ptr->begin();
  auto color_iter = m_value_vector.begin();
  while (name_iter != m_filter_name_vector_ptr->end()) {
    if (*name_iter == name) {
      break;
    }
    ++name_iter;
    ++color_iter;
  }
  if (name_iter != m_filter_name_vector_ptr->end()) {
    found_ptr = unique_ptr<ColorErrorPair>{new ColorErrorPair{*color_iter} };
  }

  return move(found_ptr);
}


} // namespace PHZ_SOMBiasCorrection
} // end of namespace Euclid
