package arena;

import static org.junit.jupiter.api.Assertions.*;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import java.util.List;

import comportamientos.ComportamientoOfensivo;

class EntrenadorTest {

  private Criatura thornox;
  private Criatura tidefin;
  private Criatura blazetail;
  private Entrenador rival;

  @BeforeEach
  void setUp () {
    thornox = Catalogo.thornox();
    tidefin = Catalogo.tidefin();
    blazetail = Catalogo.blazetail();
    rival = new Entrenador("Rival", new ComportamientoOfensivo(), List.of(thornox, tidefin, blazetail));
  }

  @Test
  void empiezaConLaPrimeraYTresPociones () {
    assertEquals("Rival", rival.getNombre());
    assertSame(thornox, rival.getActiva());
    assertEquals(3, rival.getPociones());
    assertEquals(List.of(thornox, tidefin, blazetail), rival.getEquipo());
    assertInstanceOf(ComportamientoOfensivo.class, rival.getComportamiento());
  }

  @Test
  void tamanhoDelEquipo () {
    ComportamientoOfensivo c = new ComportamientoOfensivo();
    assertThrows(IllegalArgumentException.class, () -> new Entrenador("Nadie", c, List.of()));
    assertThrows(IllegalArgumentException.class, () -> new Entrenador("Muchos", c,
      List.of(Catalogo.thornox(), Catalogo.tidefin(), Catalogo.blazetail(), Catalogo.leafbit())));
    assertDoesNotThrow(() -> new Entrenador("Solo", c, List.of(Catalogo.aquabub())));
    assertThrows(IllegalArgumentException.class, () -> new Entrenador("Repe", c, List.of(thornox, thornox)));
  }

  @Test
  void reservaSinActivaNiDebilitadas () {
    assertEquals(List.of(tidefin, blazetail), rival.getReservaDisponible());
    tidefin.recibirDanho(100);
    assertEquals(List.of(blazetail), rival.getReservaDisponible());
  }

  @Test
  void cambiarDeCriatura () {
    rival.cambiarA(blazetail);
    assertSame(blazetail, rival.getActiva());
    assertThrows(IllegalArgumentException.class, () -> rival.cambiarA(blazetail));
    assertThrows(IllegalArgumentException.class, () -> rival.cambiarA(Catalogo.leafbit()));
    tidefin.recibirDanho(100);
    assertThrows(IllegalArgumentException.class, () -> rival.cambiarA(tidefin));
  }

  @Test
  void seAcabanLasPociones () {
    for (int i = 0; i < 3; i++) rival.gastarPocion();
    assertEquals(0, rival.getPociones());
    assertThrows(IllegalStateException.class, () -> rival.gastarPocion());
  }

  @Test
  void puedeCombatirMientrasQuedeAlguna () {
    thornox.recibirDanho(100);
    tidefin.recibirDanho(100);
    assertTrue(rival.puedeCombatir());
    blazetail.recibirDanho(100);
    assertFalse(rival.puedeCombatir());
  }
}
