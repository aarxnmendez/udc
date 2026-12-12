package eventos;

import static org.junit.jupiter.api.Assertions.*;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import java.util.List;

import alteraciones.Dormida;
import alteraciones.Envenenada;
import arena.Catalogo;
import arena.Criatura;
import arena.Entrenador;
import comportamientos.ComportamientoOfensivo;

class EventosTest {

  private RegistroCombate registro;
  private Criatura thornox;
  private Entrenador rival;

  @BeforeEach
  void setUp () {
    registro = new RegistroCombate();
    thornox = Catalogo.thornox();
    rival = new Entrenador("Rival", new ComportamientoOfensivo(), List.of(thornox, Catalogo.tidefin()));
  }

  @Test
  void formatoDelRegistro () {
    Criatura tidefin = rival.getEquipo().get(1);
    registro.inicioTurno(4, rival);
    registro.criaturaEnviada(rival, thornox);
    registro.criaturaCambiada(rival, thornox, tidefin);
    registro.movimientoUsado(thornox, thornox.getMovimientos().get(1));
    registro.alteracionTerminada(thornox, new Envenenada());
    registro.noPuedeActuar(thornox, new Dormida());
    registro.finCombate(rival, 12);

    assertEquals(List.of(
      "--- Turno 4 (Rival) ---",
      "Rival envía a Thornox.",
      "Rival retira a Thornox y envía a Tidefin.",
      "Thornox usa Espora Venenosa.",
      "Thornox ya no está envenenado.",
      "Thornox está dormido y no puede actuar.",
      "¡Rival gana el combate en 12 turnos!"), registro.getLineas());
  }

  @Test
  void danhoDeLasAlteracionesSeRegistra () {
    thornox.alterar(new Envenenada());
    thornox.finDeTurno(registro);
    assertEquals(List.of("Thornox está envenenado y sufre 12 puntos de daño. [88/100 PV]"), registro.getLineas());
  }

  @Test
  void elNotificadorAvisaATodos () {
    RegistroCombate otro = new RegistroCombate();
    Notificador notificador = new Notificador();
    notificador.suscribir(registro);
    notificador.suscribir(otro);
    notificador.criaturaDebilitada(thornox);
    assertEquals(List.of("¡Thornox se ha debilitado!"), registro.getLineas());
    assertEquals(registro.getLineas(), otro.getLineas());
  }

  @Test
  void desuscribirse () {
    Notificador notificador = new Notificador();
    notificador.suscribir(registro);
    notificador.desuscribir(registro);
    notificador.inicioTurno(1, rival);
    assertTrue(registro.getLineas().isEmpty());
  }

  @Test
  void observadorSinMetodosNoHaceNada () {
    // Todos los eventos tienen implementación vacía por defecto
    Notificador notificador = new Notificador();
    notificador.suscribir(new ObservadorCombate() {});
    assertDoesNotThrow(() -> {
      notificador.criaturaEnviada(rival, thornox);
      notificador.criaturaCambiada(rival, thornox, thornox);
      notificador.inicioTurno(1, rival);
      notificador.pocionUsada(rival, thornox);
      notificador.movimientoUsado(thornox, thornox.getMovimientos().getFirst());
      notificador.danhoRecibido(thornox, 1);
      notificador.curacion(thornox, 1);
      notificador.alteracionAplicada(thornox, new Dormida());
      notificador.alteracionSinEfecto(thornox, new Dormida());
      notificador.noPuedeActuar(thornox, new Dormida());
      notificador.danhoPorAlteracion(thornox, new Envenenada(), 1);
      notificador.alteracionTerminada(thornox, new Dormida());
      notificador.criaturaDebilitada(thornox);
      notificador.finCombate(rival, 1);
    });
  }

  @Test
  void estadisticasCuentanTodoElDanho () {
    Estadisticas stats = new Estadisticas();
    stats.inicioTurno(1, rival);
    stats.inicioTurno(2, rival);
    stats.danhoRecibido(thornox, 20);
    stats.danhoPorAlteracion(thornox, new Envenenada(), 12);
    stats.pocionUsada(rival, thornox);
    stats.criaturaDebilitada(thornox);
    stats.finCombate(rival, 2);

    assertEquals(2, stats.getTurnos());
    assertEquals(32, stats.getDanhoTotal());
    assertEquals(1, stats.getPocionesUsadas());
    assertEquals(1, stats.getDebilitadas());
    assertEquals(List.of("======== ESTADÍSTICAS ========", "Turnos: 2", "Daño total: 32",
      "Pociones usadas: 1", "Criaturas debilitadas: 1"), stats.getLineas());
  }

  @Test
  void comentarista () {
    Comentarista comentarista = new Comentarista();
    comentarista.inicioTurno(1, rival);
    comentarista.criaturaDebilitada(thornox);
    comentarista.finCombate(rival, 3);
    assertEquals(List.of("[Comentarista] ¡Qué golpe! Thornox no puede más y abandona la arena.",
      "[Comentarista] ¡Enhorabuena a Rival!"), comentarista.getLineas());
  }
}
