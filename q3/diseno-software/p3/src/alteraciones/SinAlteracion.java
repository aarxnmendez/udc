package alteraciones;

import arena.Criatura;
import eventos.ObservadorCombate;

public class SinAlteracion implements Alteracion {

  private static final SinAlteracion instancia = new SinAlteracion();

  private SinAlteracion () {}

  public static SinAlteracion getInstancia () { return instancia; }

  @Override
  public String getNombre () { return "sin alteración"; }

  @Override
  public boolean esAlteracion () { return false; }

  @Override
  public boolean permiteMovimiento () { return true; }

  @Override
  public void alFinalDelTurno (Criatura c, ObservadorCombate obs) {}

  @Override
  public Alteracion nueva () { return instancia; }
}
