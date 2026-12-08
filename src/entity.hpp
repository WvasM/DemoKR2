#pragma once

class ICoords {
public:
  virtual ~ICoords() = default;
  virtual void place(unsigned x, unsigned y) = 0;
};

class Coords : public ICoords {
private:
  unsigned x_;
  unsigned y_;

public:
  void place(unsigned x, unsigned y) override {
    x_ = x;
    y_ = y;
  }

  unsigned getX() { return x_; }
  unsigned getY() { return y_; }
};

class BaseCrate
    : public Coords {
public:
  BaseCrate(unsigned x, unsigned y) { place(x, y); }
};

class ITemp {
public:
  virtual ~ITemp() = default;
  virtual unsigned getTemp() = 0;
};

class Temp : public ITemp {
private:
  unsigned temp_;

public:
  Temp(unsigned temp) : temp_(temp) {}
  unsigned getTemp() override { return temp_; }
  void setTemp(unsigned temp) { temp_ = temp; }
};

class IPressure {
public:
  virtual ~IPressure() = default;
  virtual unsigned getPressure() = 0;
};

class Pressure
    : public IPressure {
private:
  unsigned pres_;

public:
  Pressure(unsigned pres) : pres_(pres) {}
  unsigned getPressure() { return pres_; }
  void setPressure(unsigned pres) { pres_ = pres; }
};

class IArmored {
public:
  virtual ~IArmored() = default;
};

class Armored : public IArmored {
};

class TempCrate
    : public BaseCrate, public Temp {
public:
  TempCrate(unsigned x, unsigned y, unsigned temp)
      : BaseCrate(x, y), Temp(temp) {}
};

class PressureCrate
    : public BaseCrate, public Pressure {
public:
  PressureCrate(unsigned x, unsigned y, unsigned pres)
      : BaseCrate(x, y), Pressure(pres) {}
};

class TempPressureCrate
    : public BaseCrate, public Temp, public Pressure {
public:
  TempPressureCrate(unsigned x, unsigned y, unsigned temp, unsigned pres)
      : BaseCrate(x, y), Temp(temp), Pressure(pres) {}
};

class ArmoredCrate
    : public BaseCrate, public Armored {
public:
  using BaseCrate::BaseCrate;
};

class TempArmoredCrate
    : public TempCrate, public Armored {
public:
  using TempCrate::TempCrate;
};

class TempPressureArmoredCrate
    : public TempPressureCrate, public Armored {
public:
  using TempPressureCrate::TempPressureCrate;
};

class PressureArmoredCrate
    : public PressureCrate, public Armored {
public:
  using PressureCrate::PressureCrate;
};
