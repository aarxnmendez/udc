package movimientos;

import arena.Criatura;
import eventos.ObservadorCombate;

public abstract class Movimiento {

  private final String nombre;

  protected Movimiento (String nombre) { this.nombre = nombre; }

  public abstract void usar (Criatura usuario, Criatura rival, ObservadorCombate obs);

  // Por defecto un movimiento no hace daño ni altera ni cura
  public int calcularDanho (Criatura usuario, Criatura rival) { return 0; }

  public boolean esAlteracion () { return false; }

  public boolean esCuracionDisponible () { return false; }

  // Getters
  public String getNombre () { return this.nombre; }
}
