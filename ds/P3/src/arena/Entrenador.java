package arena;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

import acciones.Accion;
import comportamientos.Comportamiento;

public class Entrenador {

  public static final int MAXIMO_CRIATURAS = 3;
  public static final int POCIONES_INICIALES = 3;
  public static final int CURACION_POCION = 30;

  private final String nombre;
  private final List<Criatura> equipo;
  private final Comportamiento comportamiento;
  private Criatura activa;
  private int pociones = POCIONES_INICIALES;

  public Entrenador (String nombre, Comportamiento comportamiento, List<Criatura> equipo) {
    if (equipo.isEmpty() || equipo.size() > MAXIMO_CRIATURAS)
      throw new IllegalArgumentException("El equipo debe tener de 1 a 3 criaturas");
    for (int i = 0; i < equipo.size(); i++) {
      if (equipo.indexOf(equipo.get(i)) != i)
        throw new IllegalArgumentException("Una criatura no puede estar dos veces en el equipo");
    }
    this.nombre = nombre;
    this.comportamiento = comportamiento;
    this.equipo = new ArrayList<>(equipo);
    this.activa = this.equipo.getFirst();
  }

  public Accion decidirAccion (Criatura rival) {
    return comportamiento.decidirAccion(this, rival);
  }

  public Criatura elegirSustituta () {
    return comportamiento.elegirSustituta(getReservaDisponible());
  }

  public void cambiarA (Criatura nueva) {
    if (!getReservaDisponible().contains(nueva))
      throw new IllegalArgumentException(nueva.getNombre() + " no está disponible en la reserva");
    this.activa = nueva;
  }

  public void gastarPocion () {
    if (pociones == 0) throw new IllegalStateException(nombre + " no tiene pociones");
    pociones--;
  }

  // Criaturas de la reserva que todavía pueden combatir
  public List<Criatura> getReservaDisponible () {
    List<Criatura> disponibles = new ArrayList<>();
    for (Criatura c : equipo) {
      if (c != activa && !c.estaDebilitada()) disponibles.add(c);
    }
    return disponibles;
  }

  public boolean puedeCombatir () {
    for (Criatura c : equipo) {
      if (!c.estaDebilitada()) return true;
    }
    return false;
  }

  // Getters
  public String getNombre () { return this.nombre; }
  public List<Criatura> getEquipo () { return Collections.unmodifiableList(equipo); }
  public Comportamiento getComportamiento () { return this.comportamiento; }
  public Criatura getActiva () { return this.activa; }
  public int getPociones () { return this.pociones; }
}
