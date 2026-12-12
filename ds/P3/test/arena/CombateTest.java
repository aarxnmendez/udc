package arena;

import static org.junit.jupiter.api.Assertions.*;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import java.util.List;

import alteraciones.Envenenada;
import comportamientos.ComportamientoAlterador;
import comportamientos.ComportamientoDefensivo;
import comportamientos.ComportamientoOfensivo;
import eventos.Comentarista;
import eventos.Estadisticas;
import eventos.RegistroCombate;
import movimientos.MovimientoDanho;

class CombateTest {

  private RegistroCombate registro;
  private Entrenador jugador;
  private Entrenador rival;
  private Combate combate;

  @BeforeEach
  void setUp () {
    jugador = new Entrenador("Jugador", new ComportamientoDefensivo(),
      List.of(Catalogo.flameling(), Catalogo.aquabub(), Catalogo.leafbit()));
    rival = new Entrenador("Rival", new ComportamientoOfensivo(),
      List.of(Catalogo.thornox(), Catalogo.tidefin(), Catalogo.blazetail()));
    combate = new Combate(jugador, rival);
    registro = new RegistroCombate();
    combate.suscribir(registro);
  }

  @Test
  void combateCompletoDefensivoContraOfensivo () {
    Estadisticas stats = new Estadisticas();
    combate.suscribir(stats);
    combate.jugar();

    assertTrue(combate.estaTerminado());
    assertSame(jugador, combate.getGanador());
    assertEquals(57, combate.getTurno());
    assertEquals(57, stats.getTurnos());
    assertEquals(528, stats.getDanhoTotal());
    assertEquals(3, stats.getPocionesUsadas());
    assertEquals(4, stats.getDebilitadas());

    List<String> lineas = registro.getLineas();

    assertEquals(List.of(
      "Jugador envía a Flameling.",
      "Rival envía a Thornox.",
      "--- Turno 1 (Jugador) ---",
      "Flameling usa Niebla Tóxica.",
      "Thornox ahora está envenenado.",
      "--- Turno 2 (Rival) ---",
      "Thornox usa Látigo de Zarza.",
      "Flameling recibe 28 puntos de daño. [52/80 PV]",
      "Thornox está envenenado y sufre 12 puntos de daño. [88/100 PV]",
      "--- Turno 3 (Jugador) ---",
      "Flameling usa Brasa.",
      "Thornox recibe 20 puntos de daño. [68/100 PV]",
      "--- Turno 4 (Rival) ---",
      "Thornox usa Látigo de Zarza.",
      "Flameling recibe 28 puntos de daño. [24/80 PV]",
      "Thornox está envenenado y sufre 12 puntos de daño. [56/100 PV]",
      "--- Turno 5 (Jugador) ---",
      "Flameling usa Brasa.",
      "Thornox recibe 20 puntos de daño. [36/100 PV]",
      "--- Turno 6 (Rival) ---",
      "Thornox usa Látigo de Zarza.",
      "Flameling recibe 28 puntos de daño. [0/80 PV]",
      "¡Flameling se ha debilitado!",
      "Thornox está envenenado y sufre 12 puntos de daño. [24/100 PV]",
      "Thornox ya no está envenenado.",
      "Jugador envía a Aquabub.",
      "--- Turno 7 (Jugador) ---",
      "Aquabub usa Nana.",
      "Thornox ahora está dormido.",
      "--- Turno 8 (Rival) ---",
      "Thornox está dormido y no puede actuar.",
      "--- Turno 9 (Jugador) ---",
      "Aquabub usa Chorro de Agua.",
      "Thornox recibe 16 puntos de daño. [8/100 PV]",
      "--- Turno 10 (Rival) ---",
      "Rival usa una poción en Thornox (quedan 2).",
      "Thornox recupera 30 PV. [38/100 PV]",
      "--- Turno 11 (Jugador) ---",
      "Aquabub usa Chorro de Agua.",
      "Thornox recibe 16 puntos de daño. [22/100 PV]",
      "--- Turno 12 (Rival) ---",
      "Thornox está dormido y no puede actuar.",
      "Thornox ya no está dormido."), lineas.subList(0, 43));

    assertEquals(List.of(
      "--- Turno 57 (Jugador) ---",
      "Aquabub usa Chorro de Agua.",
      "Blazetail recibe 20 puntos de daño. [0/90 PV]",
      "¡Blazetail se ha debilitado!",
      "¡Jugador gana el combate en 57 turnos!"), lineas.subList(lineas.size() - 5, lineas.size()));

    assertEquals(List.of(
      "======== ESTADÍSTICAS ========",
      "Turnos: 57",
      "Daño total: 528",
      "Pociones usadas: 3",
      "Criaturas debilitadas: 4"), stats.getLineas());
  }

  @Test
  void losTurnosSeAlternan () {
    assertEquals(0, combate.getTurno());
    combate.jugarTurno();
    assertEquals("--- Turno 1 (Jugador) ---", registro.getLineas().get(2));
    combate.jugarTurno();
    assertTrue(registro.getLineas().contains("--- Turno 2 (Rival) ---"));
    assertEquals(2, combate.getTurno());
    assertSame(jugador, combate.getPrimero());
    assertSame(rival, combate.getSegundo());
  }

  @Test
  void desuscribirDelCombate () {
    combate.desuscribir(registro);
    combate.jugarTurno();
    assertTrue(registro.getLineas().isEmpty());
  }

  @Test
  void trasTerminarNoHayMasTurnos () {
    combate.jugar();
    int lineas = registro.getLineas().size();
    assertThrows(IllegalStateException.class, () -> combate.jugarTurno());
    assertEquals(lineas, registro.getLineas().size());
  }

  @Test
  void noPuedeLucharContraSiMismo () {
    assertThrows(IllegalArgumentException.class, () -> new Combate(jugador, jugador));
  }

  @Test
  void siCaenLosDosGanaElDelTurno () {
    // El atacante tumba a la última del rival y luego cae él por el veneno
    Criatura kamikaze = new Criatura("Kamikaze", 8, 50, 50,
      new MovimientoDanho("Golpe", 40), new MovimientoDanho("Otro", 10));
    Criatura victima = new Criatura("Víctima", 10, 50, 50,
      new MovimientoDanho("Golpe", 40), new MovimientoDanho("Otro", 10));
    kamikaze.recibirDanho(7);
    kamikaze.alterar(new Envenenada());
    victima.recibirDanho(9);

    Entrenador a = new Entrenador("A", new ComportamientoOfensivo(), List.of(kamikaze));
    Entrenador b = new Entrenador("B", new ComportamientoOfensivo(), List.of(victima));
    Combate empate = new Combate(a, b);
    empate.jugarTurno();

    assertTrue(kamikaze.estaDebilitada());
    assertTrue(victima.estaDebilitada());
    assertSame(a, empate.getGanador());
  }

  @Test
  void ganaElRivalSiCaeLaUltimaDelQueJuega () {
    Criatura debil = new Criatura("Débil", 8, 10, 10,
      new MovimientoDanho("Golpe", 1), new MovimientoDanho("Otro", 1));
    debil.recibirDanho(7);
    debil.alterar(new Envenenada());
    Entrenador a = new Entrenador("A", new ComportamientoOfensivo(), List.of(debil));
    for (int i = 0; i < 3; i++) a.gastarPocion();
    Combate c = new Combate(a, rival);
    c.jugarTurno();
    assertSame(rival, c.getGanador());
    assertEquals(1, c.getTurno());
  }

  @Test
  void laSustitucionNoGastaTurno () {
    // Flameling cae en el turno 6 y Aquabub ya actúa en el 7
    for (int i = 0; i < 6; i++) combate.jugarTurno();
    assertEquals("Aquabub", jugador.getActiva().getNombre());
    assertEquals(6, combate.getTurno());
    assertEquals("Jugador envía a Aquabub.", registro.getLineas().getLast());
  }

  @Test
  void combateConAmpliaciones () {
    // El alterador y el comentarista se añaden sin tocar el combate
    Entrenador brujo = new Entrenador("Brujo", new ComportamientoAlterador(),
      List.of(Catalogo.blazetail(), Catalogo.aquabub()));
    Combate otro = new Combate(brujo, rival);
    Comentarista comentarista = new Comentarista();
    otro.suscribir(comentarista);
    otro.jugar();

    assertTrue(otro.estaTerminado());
    assertNotNull(otro.getGanador());
    assertTrue(comentarista.getLineas().getLast().startsWith("[Comentarista] ¡Enhorabuena a "));
  }
}
