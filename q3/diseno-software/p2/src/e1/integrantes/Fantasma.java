package e1.integrantes;

public class Fantasma extends Residente {

  @Override
  public double galeonesPorHorrocrux () { return 80; }

  @Override
  public String getCategoria () { return "Fantasma de " + getCasa(); }
}
