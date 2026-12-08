#pragma once
#include "entity.hpp"
#include <cstddef>
#include <memory>
#include <vector>

class ICrateRepo {
public:
  virtual ~ICrateRepo() = default;
  virtual void addCrate(std::unique_ptr<BaseCrate> crate) = 0;
  virtual std::unique_ptr<BaseCrate> popCrate(unsigned x, unsigned y) = 0;
  virtual BaseCrate *getCrate(unsigned x, unsigned y) = 0;
  virtual void deleteCrate(unsigned x, unsigned y) = 0;
  virtual std::vector<BaseCrate *> getCrates() const = 0;
};

class CrateRepo : public ICrateRepo {
private:
  std::size_t n_;
  std::size_t m_;
  std::vector<std::unique_ptr<BaseCrate>> crates;

public:
  CrateRepo(std::size_t n, std::size_t m) : n_(n), m_(m), crates(n * m) {}

  void addCrate(std::unique_ptr<BaseCrate> crate) override;
  std::unique_ptr<BaseCrate> popCrate(unsigned x, unsigned y) override;
  BaseCrate *getCrate(unsigned x, unsigned y) override;
  void deleteCrate(unsigned x, unsigned y) override;
  std::vector<BaseCrate *> getCrates() const override;
};
