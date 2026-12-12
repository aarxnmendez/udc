package alteraciones;

import arena.Criatura;
import eventos.ObservadorCombate;

public abstract class AlteracionDanhina extends AlteracionTemporal {

  public static final int DIVISOR_DANHO = 8;

  public int calcularDanho (Criatura c) {
    return Math.max(1, c.getPvMaximos() / DIVISOR_DANHO);
  }

  @Override
  public boolean permiteMovimiento () { return true; }

  @Override
  protected void aplicarEfecto (Criatura c, ObservadorCombate obs) {
    int danho = calcularDanho(c);
    c.recibirDanho(danho);
    obs.danhoPorAlteracion(c, this, danho);
    if (c.estaDebilitada()) obs.criaturaDebilitada(c);
  }
}
