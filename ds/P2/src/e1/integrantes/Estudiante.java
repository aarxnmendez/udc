package e1.integrantes;

public class Estudiante extends Residente {

  @Override
  public double galeonesPorHorrocrux () { return 90; }

  @Override
  public String getCategoria () { return "Estudiante de " + getCasa(); }
}
