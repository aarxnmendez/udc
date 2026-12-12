package movimientos;

import arena.Criatura;
import eventos.ObservadorCombate;

public class MovimientoCuracion extends Movimiento {

  public static final int USOS_MAXIMOS = 2;

  private final int cantidad;
  private int usosRestantes = USOS_MAXIMOS;

  public MovimientoCuracion (String nombre, int cantidad) {
    super(nombre);
    if (cantidad <= 0) throw new IllegalArgumentException("La curación debe ser positiva");
    this.cantidad = cantidad;
  }

  @Override
  public boolean esCuracionDisponible () { return usosRestantes > 0; }

  @Override
  public void usar (Criatura usuario, Criatura rival, ObservadorCombate obs) {
    if (!esCuracionDisponible())
      throw new IllegalStateException(getNombre() + " ya no se puede usar");
    usosRestantes--;
    obs.curacion(usuario, usuario.curar(cantidad));
  }

  // Getters
  public int getCantidad () { return this.cantidad; }
  public int getUsosRestantes () { return this.usosRestantes; }
}
