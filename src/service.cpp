#include "service.hpp"
#include <stdexcept>
#include <utility>

static unsigned diff(unsigned a, unsigned b) { return a > b ? a - b : b - a; }

static bool isNear(BaseCrate &a, BaseCrate &b, unsigned dist) {
  return &a != &b &&
         diff(a.getX(), b.getX()) + diff(a.getY(), b.getY()) <= dist;
}

unsigned TempStrategy::addDanger(BaseCrate &crate,
                                 const std::vector<BaseCrate *> &all) {
  auto *temp = dynamic_cast<ITemp *>(&crate);
  if (!temp)
    return 0;

  for (BaseCrate *other : all)
    if (isNear(crate, *other, 1) && !dynamic_cast<ITemp *>(other))
      return temp->getTemp();
  return 0;
}

unsigned PressurePairStrategy::addDanger(BaseCrate &crate,
                                         const std::vector<BaseCrate *> &all) {
  auto *pres = dynamic_cast<IPressure *>(&crate);
  if (!pres)
    return 0;

  unsigned danger = 0;
  for (BaseCrate *other : all)
    if (isNear(crate, *other, 1) && dynamic_cast<IPressure *>(other))
      danger += pres->getPressure() * 10;
  return danger;
}

unsigned
UnarmoredPressureStrategy::addDanger(BaseCrate &crate,
                                     const std::vector<BaseCrate *> &all) {
  auto *pres = dynamic_cast<IPressure *>(&crate);
  if (!pres || dynamic_cast<IArmored *>(&crate))
    return 0;

  for (BaseCrate *other : all)
    if (isNear(crate, *other, 2) && !dynamic_cast<IArmored *>(other))
      return pres->getPressure() * 5;
  return 0;
}

unsigned StorageService::getStatus() {
  unsigned danger = 0;
  std::vector<BaseCrate *> all = storage_.getCrates();
  for (BaseCrate *crate : all)
    for (auto &strategy : strategies_)
      danger += strategy->addDanger(*crate, all);
  return danger;
}

void StorageService::addStrategy(std::unique_ptr<IStrategy> strategy) {
  if (!strategy)
    throw std::invalid_argument("null strategy");
  strategies_.push_back(std::move(strategy));
}
