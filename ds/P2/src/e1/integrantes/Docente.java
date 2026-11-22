package e1.integrantes;

import e1.Asignatura;

public class Docente extends Personal {

  private Asignatura asignatura;

  public Asignatura getAsignatura () { return this.asignatura; }
  public void setAsignatura (Asignatura asignatura) {
    this.asignatura = asignatura;
  }

  @Override
  public double galeonesPorHorrocrux () { return 50; }

  @Override
  public final double calcularRecompensa () {
    double base = galeonesPorHorrocrux() * getHorrocruxes();
    return getAsignatura() == Asignatura.DEFENSA ? base * 0.75 : base;
  }

  @Override
  public double calcularSalario () {
    return switch (getAsignatura()) {
      case DEFENSA -> 500;
      case TRANSFORMACIONES -> 400;
      case POCIONES -> 350;
      case HERBOLOGIA -> 250;
      case HISTORIA -> 200;
    };
  }

  @Override
  public String getCategoria () { return "Docente de " + getAsignatura(); }
}
