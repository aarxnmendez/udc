package arena;

import acciones.Accion;
import eventos.Notificador;
import eventos.ObservadorCombate;

public class Combate {

  private final Entrenador primero;
  private final Entrenador segundo;
  private final Notificador notificador = new Notificador();
  private int turno = 0;
  private boolean iniciado = false;
  private Entrenador ganador;

  public Combate (Entrenador primero, Entrenador segundo) {
    if (primero == segundo)
      throw new IllegalArgumentException("Un entrenador no puede combatir contra sí mismo");
    this.primero = primero;
    this.segundo = segundo;
  }

  public void suscribir (ObservadorCombate o) { notificador.suscribir(o); }

  public void desuscribir (ObservadorCombate o) { notificador.desuscribir(o); }

  public void jugar () {
    while (!estaTerminado()) jugarTurno();
  }

  public void jugarTurno () {
    if (estaTerminado()) throw new IllegalStateException("El combate ya ha terminado");
    if (!iniciado) iniciar();

    turno++;
    Entrenador actual = turno % 2 == 1 ? primero : segundo;
    Entrenador rival = actual == primero ? segundo : primero;

    notificador.inicioTurno(turno, actual);
    Accion accion = actual.decidirAccion(rival.getActiva());
    accion.ejecutar(actual, rival, notificador);
    actual.getActiva().finDeTurno(notificador);

    if (!rival.puedeCombatir() || !actual.puedeCombatir()) {
      // Si se quedan los dos sin criaturas gana el que tenía el turno
      ganador = rival.puedeCombatir() ? rival : actual;
      notificador.finCombate(ganador, turno);
      return;
    }

    sustituirSiDebilitada(actual);
    sustituirSiDebilitada(rival);
  }

  private void iniciar () {
    iniciado = true;
    notificador.criaturaEnviada(primero, primero.getActiva());
    notificador.criaturaEnviada(segundo, segundo.getActiva());
  }

  private void sustituirSiDebilitada (Entrenador e) {
    if (!e.getActiva().estaDebilitada()) return;
    Criatura nueva = e.elegirSustituta();
    e.cambiarA(nueva);
    notificador.criaturaEnviada(e, nueva);
  }

  public boolean estaTerminado () { return ganador != null; }

  // Getters
  public Entrenador getPrimero () { return this.primero; }
  public Entrenador getSegundo () { return this.segundo; }
  public int getTurno () { return this.turno; }
  public Entrenador getGanador () { return this.ganador; }
}
