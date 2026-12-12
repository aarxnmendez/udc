package arena;

import static org.junit.jupiter.api.Assertions.*;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import eventos.ObservadorCombate;
import movimientos.MovimientoDanho;

class CriaturaTest {

  private final ObservadorCombate obs = new ObservadorCombate() {};

  // Los movimientos no importan en estos tests
  private static Criatura criatura (String nombre, int pv, int ataque, int defensa) {
    return new Criatura(nombre, pv, ataque, defensa,
      new MovimientoDanho("Placaje", 40), new MovimientoDanho("Arañazo", 30));
  }

  private Criatura flameling;

  @BeforeEach
  void setUp () { flameling = criatura("Flameling", 80, 55, 40); }

  @Test
  void empiezaConLaVidaAlMaximo () {
    assertEquals("Flameling", flameling.getNombre());
    assertEquals(80, flameling.getPvMaximos());
    assertEquals(80, flameling.getPv());
    assertEquals(55, flameling.getAtaque());
    assertEquals(40, flameling.getDefensa());
    assertFalse(flameling.estaDebilitada());
  }

  @Test
  void elDanhoNoBajaDeCero () {
    flameling.recibirDanho(28);
    assertEquals(52, flameling.getPv());
    flameling.recibirDanho(100);
    assertEquals(0, flameling.getPv());
    assertTrue(flameling.estaDebilitada());
  }

  @Test
  void curarNoSuperaElMaximo () {
    flameling.recibirDanho(56);
    flameling.curar(30);
    assertEquals(54, flameling.getPv());
    flameling.curar(30);
    assertEquals(80, flameling.getPv());
  }

  @Test
  void unaDebilitadaNoSePuedeCurar () {
    flameling.recibirDanho(80);
    flameling.curar(30);
    assertEquals(0, flameling.getPv());
    assertTrue(flameling.estaDebilitada());
  }

  @Test
  void valoresNoValidos () {
    assertThrows(IllegalArgumentException.class, () -> criatura("Mala", 0, 10, 10));
    assertThrows(IllegalArgumentException.class, () -> criatura("Mala", 10, 0, 10));
    assertThrows(IllegalArgumentException.class, () -> criatura("Mala", 10, 10, 0));
    assertThrows(IllegalArgumentException.class, () -> flameling.recibirDanho(-5));
    assertThrows(IllegalArgumentException.class, () -> flameling.curar(-5));
    assertEquals(80, flameling.getPv());
  }
}
