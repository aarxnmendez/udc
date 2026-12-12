package alteraciones;

import static org.junit.jupiter.api.Assertions.*;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import arena.Criatura;
import eventos.ObservadorCombate;
import eventos.RegistroCombate;
import movimientos.MovimientoDanho;

class AlteracionesTest {

  private final ObservadorCombate obs = new ObservadorCombate() {};

  // Los movimientos no importan en estos tests
  private static Criatura criatura (String nombre, int pv, int ataque, int defensa) {
    return new Criatura(nombre, pv, ataque, defensa,
      new MovimientoDanho("Placaje", 40), new MovimientoDanho("Arañazo", 30));
  }

  private Criatura thornox;

  @BeforeEach
  void setUp () { thornox = criatura("Thornox", 100, 50, 55); }

  @Test
  void empiezaSinAlteracion () {
    assertFalse(thornox.tieneAlteracion());
    assertSame(SinAlteracion.getInstancia(), thornox.getAlteracion());
    assertTrue(thornox.puedeUsarMovimientos());
    thornox.finDeTurno(obs);
    assertEquals(100, thornox.getPv());
  }

  @Test
  void soloUnaAlteracionALaVez () {
    assertTrue(thornox.alterar(new Dormida()));
    assertFalse(thornox.alterar(new Envenenada()));
    assertEquals("dormido", thornox.getAlteracion().getNombre());
  }

  @Test
  void dormidaNoDejaMoverseDuranteTresTurnos () {
    Dormida dormida = new Dormida();
    thornox.alterar(dormida);
    for (int i = 0; i < 3; i++) {
      assertEquals(3 - i, dormida.getTurnosRestantes());
      assertFalse(thornox.puedeUsarMovimientos());
      thornox.finDeTurno(obs);
    }
    assertEquals(0, dormida.getTurnosRestantes());
    assertFalse(thornox.tieneAlteracion());
    assertTrue(thornox.puedeUsarMovimientos());
    assertEquals(100, thornox.getPv());
  }

  @Test
  void venenoQuitaUnOctavoCadaTurno () {
    thornox.alterar(new Envenenada());
    assertTrue(thornox.puedeUsarMovimientos());
    thornox.finDeTurno(obs);
    assertEquals(88, thornox.getPv());
    thornox.finDeTurno(obs);
    thornox.finDeTurno(obs);
    assertEquals(64, thornox.getPv());
    assertFalse(thornox.tieneAlteracion());
    thornox.finDeTurno(obs);
    assertEquals(64, thornox.getPv());
  }

  @Test
  void confusionQuitaUnOctavoCadaTurno () {
    Criatura flameling = criatura("Flameling", 80, 55, 40);
    flameling.alterar(new Confusa());
    assertTrue(flameling.puedeUsarMovimientos());
    flameling.finDeTurno(obs);
    assertEquals(70, flameling.getPv());
    assertEquals("confuso", flameling.getAlteracion().getNombre());
  }

  @Test
  void danhoMinimoDeUno () {
    Criatura pequenha = criatura("Pequeña", 5, 10, 10);
    pequenha.alterar(new Envenenada());
    pequenha.finDeTurno(obs);
    assertEquals(4, pequenha.getPv());
  }

  @Test
  void puedeDebilitarse () {
    Criatura pequenha = criatura("Pequeña", 2, 10, 10);
    pequenha.alterar(new Envenenada());
    pequenha.finDeTurno(obs);
    pequenha.finDeTurno(obs);
    assertTrue(pequenha.estaDebilitada());
    assertFalse(pequenha.puedeUsarMovimientos());
  }

  @Test
  void siCaeEnElUltimoTurnoNoSeAvisaDelFin () {
    RegistroCombate registro = new RegistroCombate();
    Criatura pequenha = criatura("Pequeña", 16, 10, 10);
    pequenha.recibirDanho(10);
    pequenha.alterar(new Envenenada());
    for (int i = 0; i < 3; i++) pequenha.finDeTurno(registro);

    assertTrue(pequenha.estaDebilitada());
    assertEquals("¡Pequeña se ha debilitado!", registro.getLineas().getLast());

    // Debilitada ya no le pasa nada al acabar el turno
    pequenha.finDeTurno(registro);
    assertEquals(4, registro.getLineas().size());
  }

  @Test
  void paralisisAlternaEmpezandoSinPoder () {
    thornox.alterar(new Paralizada());
    assertFalse(thornox.puedeUsarMovimientos());
    thornox.finDeTurno(obs);
    assertTrue(thornox.puedeUsarMovimientos());
    thornox.finDeTurno(obs);
    assertFalse(thornox.puedeUsarMovimientos());
    thornox.finDeTurno(obs);
    assertFalse(thornox.tieneAlteracion());
    assertTrue(thornox.puedeUsarMovimientos());
  }

  @Test
  void nombresDeLasAlteraciones () {
    assertEquals("sin alteración", SinAlteracion.getInstancia().getNombre());
    assertEquals("dormido", new Dormida().getNombre());
    assertEquals("envenenado", new Envenenada().getNombre());
    assertEquals("confuso", new Confusa().getNombre());
    assertEquals("paralizado", new Paralizada().getNombre());
  }

  @Test
  void trasTerminarSePuedeAlterarDeNuevo () {
    thornox.alterar(new Dormida());
    for (int i = 0; i < 3; i++) thornox.finDeTurno(obs);
    assertTrue(thornox.alterar(new Envenenada()));
  }

  @Test
  void nuevaDaOtraIgualSinGastar () {
    Dormida usada = new Dormida();
    thornox.alterar(usada);
    thornox.finDeTurno(obs);
    Alteracion copia = usada.nueva();
    assertNotSame(usada, copia);
    assertInstanceOf(Dormida.class, copia);
    assertEquals(3, ((Dormida) copia).getTurnosRestantes());
    assertInstanceOf(Envenenada.class, new Envenenada().nueva());
    assertInstanceOf(Confusa.class, new Confusa().nueva());
    assertInstanceOf(Paralizada.class, new Paralizada().nueva());
    assertSame(SinAlteracion.getInstancia(), SinAlteracion.getInstancia().nueva());
  }
}
