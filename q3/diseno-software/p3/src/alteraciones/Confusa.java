package alteraciones;

public class Confusa extends AlteracionDanhina {

  @Override
  public String getNombre () { return "confuso"; }

  @Override
  public Alteracion nueva () { return new Confusa(); }
}
