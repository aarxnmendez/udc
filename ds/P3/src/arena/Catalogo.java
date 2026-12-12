package arena;

import alteraciones.Confusa;
import alteraciones.Dormida;
import alteraciones.Envenenada;
import movimientos.MovimientoAlteracion;
import movimientos.MovimientoCuracion;
import movimientos.MovimientoDanho;

public class Catalogo {

  private Catalogo () {}

  public static Criatura flameling () {
    return new Criatura("Flameling", 80, 55, 40,
      new MovimientoDanho("Brasa", 40),
      new MovimientoAlteracion("Niebla Tóxica", new Envenenada()));
  }

  public static Criatura blazetail () {
    return new Criatura("Blazetail", 90, 50, 45,
      new MovimientoDanho("Chorro de Fuego", 50),
      new MovimientoAlteracion("Destello Aturdidor", new Confusa()));
  }

  public static Criatura aquabub () {
    return new Criatura("Aquabub", 95, 45, 50,
      new MovimientoDanho("Chorro de Agua", 40),
      new MovimientoAlteracion("Nana", new Dormida()));
  }

  public static Criatura tidefin () {
    return new Criatura("Tidefin", 85, 55, 40,
      new MovimientoDanho("Torrente", 50),
      new MovimientoCuracion("Manantial", 25));
  }

  public static Criatura leafbit () {
    return new Criatura("Leafbit", 85, 45, 50,
      new MovimientoDanho("Hoja Cortante", 40),
      new MovimientoCuracion("Rocío Curativo", 25));
  }

  public static Criatura thornox () {
    return new Criatura("Thornox", 100, 50, 55,
      new MovimientoDanho("Látigo de Zarza", 45),
      new MovimientoAlteracion("Espora Venenosa", new Envenenada()));
  }
}
