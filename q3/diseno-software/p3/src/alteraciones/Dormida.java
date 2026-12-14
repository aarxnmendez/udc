package alteraciones;

import arena.Criatura;
import eventos.ObservadorCombate;

public class Dormida extends AlteracionTemporal {

  @Override
  public String getNombre () { return "dormido"; }

  @Override
  public boolean permiteMovimiento () { return false; }

  @Override
  protected void aplicarEfecto (Criatura c, ObservadorCombate obs) {}

  @Override
  public Alteracion nueva () { return new Dormida(); }
}
