#include "entity.hpp"
#include "repo.hpp"
#include "service.hpp"
#include <exception>
#include <iostream>
#include <memory>

int main() {
  try {
    CrateRepo repo(5, 5);

    StorageService service(repo);
    service.addStrategy(std::make_unique<TempStrategy>());
    service.addStrategy(std::make_unique<PressurePairStrategy>());
    service.addStrategy(std::make_unique<UnarmoredPressureStrategy>());

    std::cout << "Empty storage: " << service.getStatus() << std::endl;

    repo.addCrate(std::make_unique<TempCrate>(0, 0, 10));
    repo.addCrate(std::make_unique<PressureCrate>(0, 1, 2));
    repo.addCrate(std::make_unique<PressureArmoredCrate>(0, 2, 3));
    repo.addCrate(std::make_unique<BaseCrate>(4, 4));
    std::cout << "After adding crates: " << service.getStatus() << std::endl;

    repo.deleteCrate(0, 1);
    std::cout << "After deleting crate (0, 1): " << service.getStatus() << std::endl;
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}
