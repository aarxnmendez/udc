package alteraciones;

public class Envenenada extends AlteracionDanhina {

  @Override
  public String getNombre () { return "envenenado"; }

  @Override
  public Alteracion nueva () { return new Envenenada(); }
}
