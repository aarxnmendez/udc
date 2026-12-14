package alteraciones;

import arena.Criatura;
import eventos.ObservadorCombate;

public class Paralizada extends AlteracionTemporal {

  private boolean puedeMoverse = false; // En el primer turno no puede

  @Override
  public String getNombre () { return "paralizado"; }

  @Override
  public boolean permiteMovimiento () { return puedeMoverse; }

  @Override
  protected void aplicarEfecto (Criatura c, ObservadorCombate obs) { puedeMoverse = !puedeMoverse; }

  @Override
  public Alteracion nueva () { return new Paralizada(); }
}
