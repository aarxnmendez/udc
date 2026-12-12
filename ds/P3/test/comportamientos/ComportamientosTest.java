package comportamientos;

import static org.junit.jupiter.api.Assertions.*;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import java.util.List;

import acciones.Accion;
import acciones.CambiarCriatura;
import acciones.UsarMovimiento;
import acciones.UsarPocion;
import alteraciones.Confusa;
import alteraciones.Dormida;
import alteraciones.Envenenada;
import arena.Catalogo;
import arena.Criatura;
import arena.Entrenador;
import eventos.ObservadorCombate;

class ComportamientosTest {

  private Criatura flameling;
  private Criatura aquabub;
  private Criatura leafbit;
  private Criatura thornox;
  private Criatura tidefin;
  private Criatura blazetail;

  @BeforeEach
  void setUp () {
    flameling = Catalogo.flameling();
    aquabub = Catalogo.aquabub();
    leafbit = Catalogo.leafbit();
    thornox = Catalogo.thornox();
    tidefin = Catalogo.tidefin();
    blazetail = Catalogo.blazetail();
  }

  private static String movimiento (Accion a) {
    return assertInstanceOf(UsarMovimiento.class, a).getMovimiento().getNombre();
  }

  // Ofensivo

  @Test
  void ofensivoUsaPocionPorDebajoDelDiez () {
    Entrenador rival = new Entrenador("Rival", new ComportamientoOfensivo(), List.of(thornox, tidefin));
    thornox.recibirDanho(90);
    assertEquals("Látigo de Zarza", movimiento(rival.decidirAccion(flameling)));
    thornox.recibirDanho(1);
    assertInstanceOf(UsarPocion.class, rival.decidirAccion(flameling));
  }

  @Test
  void ofensivoSinPocionesAtaca () {
    Entrenador rival = new Entrenador("Rival", new ComportamientoOfensivo(), List.of(thornox));
    for (int i = 0; i < 3; i++) rival.gastarPocion();
    thornox.recibirDanho(95);
    assertEquals("Látigo de Zarza", movimiento(rival.decidirAccion(flameling)));
  }

  @Test
  void ofensivoNuncaUsaAlteraciones () {
    Entrenador rival = new Entrenador("Rival", new ComportamientoOfensivo(), List.of(blazetail));
    assertEquals("Chorro de Fuego", movimiento(rival.decidirAccion(flameling)));
  }

  @Test
  void ofensivoSacaLaDeMasAtaque () {
    ComportamientoOfensivo ofensivo = new ComportamientoOfensivo();
    assertSame(tidefin, ofensivo.elegirSustituta(List.of(blazetail, tidefin)));
    // Flameling y Tidefin empatan a 55, se queda la primera
    assertSame(flameling, ofensivo.elegirSustituta(List.of(blazetail, flameling, tidefin)));
  }

  // Defensivo

  @Test
  void defensivoUsaPocionPorDebajoDelTreinta () {
    Entrenador jugador = new Entrenador("Jugador", new ComportamientoDefensivo(), List.of(flameling, aquabub));
    flameling.recibirDanho(56);
    assertFalse(contraThornox(jugador) instanceof UsarPocion);
    flameling.recibirDanho(1);
    assertInstanceOf(UsarPocion.class, contraThornox(jugador));
  }

  private Accion contraThornox (Entrenador e) { return e.decidirAccion(thornox); }

  @Test
  void defensivoCambiaSiEstaAlterada () {
    Entrenador jugador = new Entrenador("Jugador", new ComportamientoDefensivo(),
      List.of(flameling, leafbit, aquabub));
    flameling.alterar(new Envenenada());
    CambiarCriatura cambio = assertInstanceOf(CambiarCriatura.class, contraThornox(jugador));
    assertSame(aquabub, cambio.getNueva());

    // Si la de más vida también está alterada, va a la siguiente sana
    aquabub.alterar(new Dormida());
    assertSame(leafbit, assertInstanceOf(CambiarCriatura.class, contraThornox(jugador)).getNueva());

    // Si no queda ninguna sana sigue con las demás reglas
    leafbit.alterar(new Confusa());
    assertInstanceOf(UsarMovimiento.class, contraThornox(jugador));
  }

  @Test
  void defensivoCambiaALaDeMasVidaAunqueSeaLaPrimera () {
    Entrenador jugador = new Entrenador("Jugador", new ComportamientoDefensivo(),
      List.of(flameling, aquabub, leafbit));
    flameling.alterar(new Envenenada());
    assertSame(aquabub, assertInstanceOf(CambiarCriatura.class, contraThornox(jugador)).getNueva());
  }

  @Test
  void defensivoNoCambiaAUnaDebilitada () {
    Entrenador jugador = new Entrenador("Jugador", new ComportamientoDefensivo(), List.of(flameling, aquabub));
    flameling.alterar(new Envenenada());
    aquabub.recibirDanho(95);
    assertInstanceOf(UsarMovimiento.class, contraThornox(jugador));
  }

  @Test
  void defensivoSeCuraPorDebajoDeLaMitad () {
    Entrenador jugador = new Entrenador("Jugador", new ComportamientoDefensivo(), List.of(leafbit));
    thornox.alterar(new Envenenada());
    leafbit.recibirDanho(42);
    assertEquals("Hoja Cortante", movimiento(contraThornox(jugador)));
    leafbit.recibirDanho(1);
    assertEquals("Rocío Curativo", movimiento(contraThornox(jugador)));

    // Gastados los dos usos ya no lo intenta
    ObservadorCombate nada = new ObservadorCombate() {};
    leafbit.getMovimientos().get(1).usar(leafbit, thornox, nada);
    leafbit.getMovimientos().get(1).usar(leafbit, thornox, nada);
    leafbit.recibirDanho(60);
    for (int i = 0; i < 3; i++) jugador.gastarPocion();
    assertEquals("Hoja Cortante", movimiento(contraThornox(jugador)));
  }

  @Test
  void defensivoAlteraSiElRivalEstaSano () {
    Entrenador jugador = new Entrenador("Jugador", new ComportamientoDefensivo(), List.of(flameling));
    assertEquals("Niebla Tóxica", movimiento(contraThornox(jugador)));
    thornox.alterar(new Dormida());
    assertEquals("Brasa", movimiento(contraThornox(jugador)));
  }

  @Test
  void defensivoSinAlteracionesAtaca () {
    Entrenador jugador = new Entrenador("Jugador", new ComportamientoDefensivo(), List.of(tidefin));
    assertEquals("Torrente", movimiento(contraThornox(jugador)));
  }

  @Test
  void defensivoSacaLaDeMasVida () {
    ComportamientoDefensivo defensivo = new ComportamientoDefensivo();
    assertSame(aquabub, defensivo.elegirSustituta(List.of(leafbit, aquabub)));
    aquabub.recibirDanho(20);
    assertSame(leafbit, defensivo.elegirSustituta(List.of(leafbit, aquabub)));
  }

  // Alterador (ampliación)

  @Test
  void alteradorPrimeroAlteraYLuegoAtaca () {
    Entrenador e = new Entrenador("Brujo", new ComportamientoAlterador(), List.of(aquabub));
    assertEquals("Nana", movimiento(e.decidirAccion(thornox)));
    thornox.alterar(new Dormida());
    assertEquals("Chorro de Agua", movimiento(e.decidirAccion(thornox)));
  }

  @Test
  void alteradorUsaPocionPorDebajoDelVeinte () {
    Entrenador e = new Entrenador("Brujo", new ComportamientoAlterador(), List.of(aquabub));
    aquabub.recibirDanho(77);
    assertInstanceOf(UsarPocion.class, e.decidirAccion(thornox));
    for (int i = 0; i < 3; i++) e.gastarPocion();
    assertEquals("Nana", movimiento(e.decidirAccion(thornox)));
  }

  @Test
  void alteradorSinMovimientoDeAlteracionAtaca () {
    Entrenador e = new Entrenador("Brujo", new ComportamientoAlterador(), List.of(tidefin));
    assertEquals("Torrente", movimiento(e.decidirAccion(thornox)));
  }

  @Test
  void alteradorSacaLaQuePuedaAlterar () {
    ComportamientoAlterador alterador = new ComportamientoAlterador();
    assertSame(blazetail, alterador.elegirSustituta(List.of(tidefin, blazetail)));
    assertSame(tidefin, alterador.elegirSustituta(List.of(tidefin, leafbit)));
  }
}
