package comportamientos;

import java.util.List;

import acciones.Accion;
import acciones.UsarMovimiento;
import acciones.UsarPocion;
import arena.Criatura;
import arena.Entrenador;

public class ComportamientoOfensivo implements Comportamiento {

  public static final int PORCENTAJE_POCION = 10;

  @Override
  public Accion decidirAccion (Entrenador entrenador, Criatura rival) {
    Criatura activa = entrenador.getActiva();
    if (activa.tienePvPorDebajoDe(PORCENTAJE_POCION) && entrenador.getPociones() > 0)
      return new UsarPocion();
    return new UsarMovimiento(activa.getMovimientoMasDanhino(rival));
  }

  // La de mas ataque, y si empatan la primera del equipo
  @Override
  public Criatura elegirSustituta (List<Criatura> disponibles) {
    Criatura mejor = disponibles.getFirst();
    for (Criatura c : disponibles) {
      if (c.getAtaque() > mejor.getAtaque()) mejor = c;
    }
    return mejor;
  }
}
