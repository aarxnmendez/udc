package comportamientos;

import java.util.List;

import acciones.Accion;
import acciones.UsarMovimiento;
import acciones.UsarPocion;
import arena.Criatura;
import arena.Entrenador;
import movimientos.Movimiento;

// Ampliación de la parte 2: intenta alterar al rival antes de atacarle
public class ComportamientoAlterador implements Comportamiento {

  public static final int PORCENTAJE_POCION = 20;

  @Override
  public Accion decidirAccion (Entrenador entrenador, Criatura rival) {
    Criatura activa = entrenador.getActiva();

    if (activa.tienePvPorDebajoDe(PORCENTAJE_POCION) && entrenador.getPociones() > 0)
      return new UsarPocion();

    if (!rival.tieneAlteracion()) {
      Movimiento m = movimientoDeAlteracion(activa);
      if (m != null) return new UsarMovimiento(m);
    }

    return new UsarMovimiento(activa.getMovimientoMasDanhino(rival));
  }

  // Saca la primera que pueda alterar, y si no hay ninguna la primera disponible
  @Override
  public Criatura elegirSustituta (List<Criatura> disponibles) {
    for (Criatura c : disponibles) {
      if (movimientoDeAlteracion(c) != null) return c;
    }
    return disponibles.getFirst();
  }

  private Movimiento movimientoDeAlteracion (Criatura c) {
    for (Movimiento m : c.getMovimientos()) {
      if (m.esAlteracion()) return m;
    }
    return null;
  }
}
