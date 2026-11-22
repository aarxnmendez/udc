package e1.integrantes;

import e1.Casa;
import e1.Integrante;

public abstract class Residente extends Integrante {

  private Casa casa;

  public Casa getCasa () { return this.casa; }
  public void setCasa (Casa casa) { this.casa = casa; }

  @Override
  public final double calcularRecompensa () {
    double base = galeonesPorHorrocrux() * getHorrocruxes();
    return this.casa == Casa.SLYTHERIN ? base * 2 : base;
  }
}
