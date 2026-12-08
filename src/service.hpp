#pragma once
#include "entity.hpp"
#include "repo.hpp"
#include <memory>
#include <vector>

class IStrategy {
public:
  virtual ~IStrategy() = default;
  virtual unsigned addDanger(BaseCrate &crate, const std::vector<BaseCrate *> &all) = 0;
};

class TempStrategy : public IStrategy {
public:
  unsigned addDanger(BaseCrate &crate, const std::vector<BaseCrate *> &all) override;
};

class PressurePairStrategy : public IStrategy {
public:
  unsigned addDanger(BaseCrate &crate, const std::vector<BaseCrate *> &all) override;
};

class UnarmoredPressureStrategy : public IStrategy {
public:
  unsigned addDanger(BaseCrate &crate, const std::vector<BaseCrate *> &all) override;
};

class IService {
public:
  virtual ~IService() = default;
  virtual unsigned getStatus() = 0;
  virtual void addStrategy(std::unique_ptr<IStrategy> strategy) = 0;
};

class StorageService : public IService {
private:
  ICrateRepo &storage_;
  std::vector<std::unique_ptr<IStrategy>> strategies_;

public:
  StorageService(ICrateRepo &storage) : storage_(storage) {}

  unsigned getStatus() override;
  void addStrategy(std::unique_ptr<IStrategy> strategy) override;
};
