package comportamientos;

import java.util.List;

import acciones.Accion;
import acciones.CambiarCriatura;
import acciones.UsarMovimiento;
import acciones.UsarPocion;
import arena.Criatura;
import arena.Entrenador;
import movimientos.Movimiento;

public class ComportamientoDefensivo implements Comportamiento {

  public static final int PORCENTAJE_POCION = 30;
  public static final int PORCENTAJE_CURACION = 50;

  @Override
  public Accion decidirAccion (Entrenador entrenador, Criatura rival) {
    Criatura activa = entrenador.getActiva();

    if (activa.tienePvPorDebajoDe(PORCENTAJE_POCION) && entrenador.getPociones() > 0)
      return new UsarPocion();

    if (activa.tieneAlteracion()) {
      Criatura sana = sanaConMasPv(entrenador.getReservaDisponible());
      if (sana != null) return new CambiarCriatura(sana);
    }

    if (activa.tienePvPorDebajoDe(PORCENTAJE_CURACION)) {
      for (Movimiento m : activa.getMovimientos()) {
        if (m.esCuracionDisponible()) return new UsarMovimiento(m);
      }
    }

    if (!rival.tieneAlteracion()) {
      for (Movimiento m : activa.getMovimientos()) {
        if (m.esAlteracion()) return new UsarMovimiento(m);
      }
    }

    return new UsarMovimiento(activa.getMovimientoMasDanhino(rival));
  }

  @Override
  public Criatura elegirSustituta (List<Criatura> disponibles) {
    Criatura mejor = disponibles.getFirst();
    for (Criatura c : disponibles) {
      if (c.getPv() > mejor.getPv()) mejor = c;
    }
    return mejor;
  }

  private Criatura sanaConMasPv (List<Criatura> reserva) {
    Criatura mejor = null;
    for (Criatura c : reserva) {
      if (!c.tieneAlteracion() && (mejor == null || c.getPv() > mejor.getPv())) mejor = c;
    }
    return mejor;
  }
}
