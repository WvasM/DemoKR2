#include "repo.hpp"
#include <stdexcept>
#include <utility>

void CrateRepo::addCrate(std::unique_ptr<BaseCrate> crate) {
  if (!crate)
    throw std::invalid_argument("null crate");

  unsigned x = crate->getX();
  unsigned y = crate->getY();
  if (x >= n_ || y >= m_)
    throw std::out_of_range("cell is outside the storage");
  if (crates[x * m_ + y])
    throw std::logic_error("cell is occupied");

  crates[x * m_ + y] = std::move(crate);
}

std::unique_ptr<BaseCrate> CrateRepo::popCrate(unsigned x, unsigned y) {
  if (x >= n_ || y >= m_)
    return nullptr;
  return std::move(crates[x * m_ + y]);
}

BaseCrate *CrateRepo::getCrate(unsigned x, unsigned y) {
  if (x >= n_ || y >= m_)
    return nullptr;
  return crates[x * m_ + y].get();
}

void CrateRepo::deleteCrate(unsigned x, unsigned y) { popCrate(x, y); }

std::vector<BaseCrate *> CrateRepo::getCrates() const {
  std::vector<BaseCrate *> res;
  for (const auto &crate : crates)
    if (crate)
      res.push_back(crate.get());
  return res;
}
