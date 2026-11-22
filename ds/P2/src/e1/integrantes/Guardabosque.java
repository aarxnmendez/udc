package e1.integrantes;

public class Guardabosque extends Personal {

  private boolean nocturnidad;

  public boolean getNocturnidad () { return this.nocturnidad; }
  public void setNocturnidad (boolean nocturnidad) {
    this.nocturnidad = nocturnidad;
  }

  @Override
  public double galeonesPorHorrocrux () { return 75; }

  @Override
  public final double calcularRecompensa () {
    return galeonesPorHorrocrux() * getHorrocruxes();
  }

  @Override
  public double calcularSalario () {
    double base = 170;
    return getNocturnidad() ? base + 10 : base;
  }

  @Override
  public String getCategoria () { return "Guardabosques"; }
}
