package movimientos;

import static org.junit.jupiter.api.Assertions.*;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import java.util.List;

import alteraciones.Dormida;
import alteraciones.Envenenada;
import arena.Catalogo;
import arena.Criatura;
import eventos.RegistroCombate;

class MovimientosTest {

  private RegistroCombate registro;
  private Criatura thornox;
  private Criatura flameling;

  @BeforeEach
  void setUp () {
    registro = new RegistroCombate();
    thornox = Catalogo.thornox();
    flameling = Catalogo.flameling();
  }

  @Test
  void formulaDeDanho () {
    Movimiento latigo = thornox.getMovimientos().get(0);
    Movimiento brasa = flameling.getMovimientos().get(0);
    assertEquals(28, latigo.calcularDanho(thornox, flameling));
    assertEquals(20, brasa.calcularDanho(flameling, thornox));
    assertEquals(45, ((MovimientoDanho) latigo).getPotencia());
  }

  @Test
  void valoresNoValidos () {
    assertThrows(IllegalArgumentException.class, () -> new MovimientoDanho("Nada", 0));
    assertThrows(IllegalArgumentException.class, () -> new MovimientoCuracion("Nada", 0));
  }

  @Test
  void elDanhoMinimoEsUno () {
    MovimientoDanho flojo = new MovimientoDanho("Flojo", 1);
    assertEquals(1, flojo.calcularDanho(flameling, thornox));
  }

  @Test
  void atacarQuitaVidaYAvisa () {
    thornox.getMovimientos().get(0).usar(thornox, flameling, registro);
    assertEquals(52, flameling.getPv());
    assertEquals(List.of("Flameling recibe 28 puntos de daño. [52/80 PV]"), registro.getLineas());
  }

  @Test
  void atacarPuedeDebilitar () {
    flameling.recibirDanho(70);
    thornox.getMovimientos().get(0).usar(thornox, flameling, registro);
    assertTrue(flameling.estaDebilitada());
    assertEquals("¡Flameling se ha debilitado!", registro.getLineas().getLast());
  }

  @Test
  void losMovimientosDeAlteracionNoHacenDanho () {
    Movimiento niebla = flameling.getMovimientos().get(1);
    assertTrue(niebla.esAlteracion());
    assertFalse(niebla.esCuracionDisponible());
    assertEquals(0, niebla.calcularDanho(flameling, thornox));
  }

  @Test
  void alterarAlRival () {
    flameling.getMovimientos().get(1).usar(flameling, thornox, registro);
    assertInstanceOf(Envenenada.class, thornox.getAlteracion());
    assertEquals(List.of("Thornox ahora está envenenado."), registro.getLineas());
  }

  @Test
  void alterarAUnoYaAlteradoNoTieneEfecto () {
    thornox.alterar(new Dormida());
    flameling.getMovimientos().get(1).usar(flameling, thornox, registro);
    assertInstanceOf(Dormida.class, thornox.getAlteracion());
    assertEquals(List.of("No tiene efecto: Thornox ya está dormido."), registro.getLineas());
  }

  @Test
  void cadaUsoCreaUnaAlteracionNueva () {
    MovimientoAlteracion nana = new MovimientoAlteracion("Nana", new Dormida());
    Criatura otro = Catalogo.tidefin();
    nana.usar(flameling, thornox, registro);
    nana.usar(flameling, otro, registro);
    assertNotSame(thornox.getAlteracion(), otro.getAlteracion());
  }

  @Test
  void curacionSoloDosVeces () {
    Criatura leafbit = Catalogo.leafbit();
    MovimientoCuracion rocio = (MovimientoCuracion) leafbit.getMovimientos().get(1);
    assertEquals(25, rocio.getCantidad());
    leafbit.recibirDanho(60);

    rocio.usar(leafbit, thornox, registro);
    assertEquals(50, leafbit.getPv());
    assertEquals(1, rocio.getUsosRestantes());
    rocio.usar(leafbit, thornox, registro);
    assertEquals(75, leafbit.getPv());

    assertFalse(rocio.esCuracionDisponible());
    assertThrows(IllegalStateException.class, () -> rocio.usar(leafbit, thornox, registro));
    assertEquals("Leafbit recupera 25 PV. [50/85 PV]", registro.getLineas().getFirst());
  }

  @Test
  void laCuracionNoPasaDelMaximo () {
    Criatura tidefin = Catalogo.tidefin();
    tidefin.recibirDanho(10);
    tidefin.getMovimientos().get(1).usar(tidefin, thornox, registro);
    assertEquals(85, tidefin.getPv());
    assertEquals(List.of("Tidefin recupera 10 PV. [85/85 PV]"), registro.getLineas());
  }

  @Test
  void movimientoMasDanhino () {
    assertEquals("Látigo de Zarza", thornox.getMovimientoMasDanhino(flameling).getNombre());
    Criatura empate = new Criatura("Empate", 50, 50, 50,
      new MovimientoDanho("Primero", 40), new MovimientoDanho("Segundo", 40));
    assertEquals("Primero", empate.getMovimientoMasDanhino(thornox).getNombre());
    Criatura otra = new Criatura("Otra", 50, 50, 50,
      new MovimientoDanho("Flojo", 10), new MovimientoDanho("Fuerte", 60));
    assertEquals("Fuerte", otra.getMovimientoMasDanhino(thornox).getNombre());
  }
}
