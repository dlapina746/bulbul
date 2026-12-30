#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>
#include "shape-utils.hpp"

namespace
{
  udalcova::Shape ** cloneArray(udalcova::Shape * const * const src, const std::size_t count)
  {
    if (count == 0)
    {
      return nullptr;
    }
    udalcova::Shape ** const copy = new udalcova::Shape *[count];
    std::size_t created = 0;
    try
    {
      for (; created < count; ++created)
      {
        copy[created] = src[created]->clone();
      }
    }
    catch (...)
    {
      for (std::size_t i = 0; i < created; ++i)
      {
        delete copy[i];
      }
      delete[] copy;
      throw;
    }
    return copy;
  }

  void throwIfEmpty(const udalcova::CompositeShape & shapes)
  {
    if (shapes.empty())
    {
      throw std::logic_error("Empty composite shape");
    }
  }
}

udalcova::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

udalcova::CompositeShape::CompositeShape(const CompositeShape & other):
  shapes_(cloneArray(other.shapes_, other.size_)),
  size_(other.size_)
{}

udalcova::CompositeShape::CompositeShape(CompositeShape && other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

udalcova::CompositeShape & udalcova::CompositeShape::operator=(const CompositeShape & other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

udalcova::CompositeShape & udalcova::CompositeShape::operator=(CompositeShape && other) noexcept
{
  if (this != &other)
  {
    clear();
    swap(other);
  }
  return *this;
}

udalcova::CompositeShape::~CompositeShape()
{
  clear();
}

void udalcova::CompositeShape::preappend(const Shape & shape)
{
  add(0, shape);
}

void udalcova::CompositeShape::append(const Shape & shape)
{
  add(size_, shape);
}

void udalcova::CompositeShape::add(const std::size_t index, const Shape & shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Wrong index");
  }
  Shape ** const bigger = new Shape *[size_ + 1];
  Shape * copy = nullptr;
  try
  {
    copy = shape.clone();
  }
  catch (...)
  {
    delete[] bigger;
    throw;
  }
  for (std::size_t i = 0; i < index; ++i)
  {
    bigger[i] = shapes_[i];
  }
  bigger[index] = copy;
  for (std::size_t i = index; i < size_; ++i)
  {
    bigger[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = bigger;
  ++size_;
}

udalcova::Shape & udalcova::CompositeShape::first()
{
  throwIfEmpty(*this);
  return *shapes_[0];
}

const udalcova::Shape & udalcova::CompositeShape::first() const
{
  throwIfEmpty(*this);
  return *shapes_[0];
}

udalcova::Shape & udalcova::CompositeShape::last()
{
  throwIfEmpty(*this);
  return *shapes_[size_ - 1];
}

const udalcova::Shape & udalcova::CompositeShape::last() const
{
  throwIfEmpty(*this);
  return *shapes_[size_ - 1];
}

udalcova::Shape & udalcova::CompositeShape::at(const std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Wrong index");
  }
  return *shapes_[index];
}

const udalcova::Shape & udalcova::CompositeShape::at(const std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Wrong index");
  }
  return *shapes_[index];
}

udalcova::Shape & udalcova::CompositeShape::get(const std::size_t index) noexcept
{
  return *shapes_[index];
}

const udalcova::Shape & udalcova::CompositeShape::get(const std::size_t index) const noexcept
{
  return *shapes_[index];
}

void udalcova::CompositeShape::remove(const std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Wrong index");
  }
  delete shapes_[index];
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    shapes_[i - 1] = shapes_[i];
  }
  --size_;
  if (size_ == 0)
  {
    delete[] shapes_;
    shapes_ = nullptr;
  }
}

void udalcova::CompositeShape::dropFirst()
{
  throwIfEmpty(*this);
  remove(0);
}

void udalcova::CompositeShape::dropLast()
{
  throwIfEmpty(*this);
  remove(size_ - 1);
}

void udalcova::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t udalcova::CompositeShape::size() const noexcept
{
  return size_;
}

bool udalcova::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

double udalcova::CompositeShape::getArea() const noexcept
{
  return sumArea(shapes_, size_);
}

udalcova::rectangle_t udalcova::CompositeShape::getFrameRect() const
{
  throwIfEmpty(*this);
  return totalFrame(shapes_, size_);
}

void udalcova::CompositeShape::swap(CompositeShape & other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}
