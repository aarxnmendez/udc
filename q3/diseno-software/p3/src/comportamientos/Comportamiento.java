package comportamientos;

import java.util.List;

import acciones.Accion;
import arena.Criatura;
import arena.Entrenador;

public interface Comportamiento {

  Accion decidirAccion (Entrenador entrenador, Criatura rival);
  Criatura elegirSustituta (List<Criatura> disponibles);
}
