package acciones;

import static org.junit.jupiter.api.Assertions.*;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import java.util.List;

import alteraciones.Dormida;
import alteraciones.Paralizada;
import arena.Catalogo;
import arena.Criatura;
import arena.Entrenador;
import comportamientos.ComportamientoDefensivo;
import comportamientos.ComportamientoOfensivo;
import eventos.RegistroCombate;

class AccionesTest {

  private RegistroCombate registro;
  private Entrenador jugador;
  private Entrenador rival;

  @BeforeEach
  void setUp () {
    registro = new RegistroCombate();
    jugador = new Entrenador("Jugador", new ComportamientoDefensivo(),
      List.of(Catalogo.flameling(), Catalogo.aquabub(), Catalogo.leafbit()));
    rival = new Entrenador("Rival", new ComportamientoOfensivo(),
      List.of(Catalogo.thornox(), Catalogo.tidefin(), Catalogo.blazetail()));
  }

  @Test
  void usarMovimiento () {
    Criatura flameling = jugador.getActiva();
    UsarMovimiento accion = new UsarMovimiento(flameling.getMovimientos().get(0));
    accion.ejecutar(jugador, rival, registro);
    assertEquals(80, rival.getActiva().getPv());
    assertEquals(List.of("Flameling usa Brasa.", "Thornox recibe 20 puntos de daño. [80/100 PV]"), registro.getLineas());
    assertEquals("Brasa", accion.getMovimiento().getNombre());
  }

  @Test
  void dormidaNoPuedeActuar () {
    Criatura flameling = jugador.getActiva();
    flameling.alterar(new Dormida());
    new UsarMovimiento(flameling.getMovimientos().get(0)).ejecutar(jugador, rival, registro);
    assertEquals(100, rival.getActiva().getPv());
    assertEquals(List.of("Flameling está dormido y no puede actuar."), registro.getLineas());
  }

  @Test
  void paralizadaPierdeElPrimerTurno () {
    Criatura flameling = jugador.getActiva();
    flameling.alterar(new Paralizada());
    new UsarMovimiento(flameling.getMovimientos().get(0)).ejecutar(jugador, rival, registro);
    assertEquals(List.of("Flameling está paralizado y no puede actuar."), registro.getLineas());
  }

  @Test
  void cambiarCriatura () {
    Criatura aquabub = jugador.getEquipo().get(1);
    CambiarCriatura accion = new CambiarCriatura(aquabub);
    accion.ejecutar(jugador, rival, registro);
    assertSame(aquabub, jugador.getActiva());
    assertSame(aquabub, accion.getNueva());
    assertEquals(List.of("Jugador retira a Flameling y envía a Aquabub."), registro.getLineas());
  }

  @Test
  void usarPocion () {
    rival.getActiva().recibirDanho(92);
    new UsarPocion().ejecutar(rival, jugador, registro);
    assertEquals(38, rival.getActiva().getPv());
    assertEquals(2, rival.getPociones());
    assertEquals(List.of("Rival usa una poción en Thornox (quedan 2).",
      "Thornox recupera 30 PV. [38/100 PV]"), registro.getLineas());
  }

  @Test
  void sinPocionesNoSePuede () {
    for (int i = 0; i < 3; i++) rival.gastarPocion();
    assertThrows(IllegalStateException.class, () -> new UsarPocion().ejecutar(rival, jugador, registro));
  }
}
