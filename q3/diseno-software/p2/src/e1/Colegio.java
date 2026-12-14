package e1;

import java.util.List;
import java.util.ArrayList;

import e1.integrantes.Docente;
import e1.integrantes.Personal;

public class Colegio {

  private final List<Integrante> integrantes = new ArrayList<>();

  public void anadirIntegrante (Integrante integrante) {
    if (integrante instanceof Docente nuevo) {
      for (Integrante i : integrantes) {
        if (i instanceof Docente d &&
            d.getAsignatura() == nuevo.getAsignatura()) {
          throw new IllegalArgumentException(
            "La asignatura " + nuevo.getAsignatura() + " ya tiene docente");
        }
      }
    }
    integrantes.add(integrante);
  }

  public String imprimirRecompensas () {
    StringBuilder resultado = new StringBuilder();
    double total = 0;

    for (Integrante i : integrantes) {
      double recompensa = i.calcularRecompensa();
      total += recompensa;
      resultado.append(i.getNombre())
        .append(" ")
        .append(i.getApellido())
        .append(" (")
        .append(i.getCategoria())
        .append(", ")
        .append(i.getHorrocruxes())
        .append(" horrocruxes): ")
        .append(recompensa)
        .append(" galeones\n");
    }

    resultado.append("La recompensa total del Colegio Hogwarts es de ")
      .append(total)
      .append(" galeones");
    return resultado.toString();
  }

  public String imprimirSalarios () {
    StringBuilder resultado = new StringBuilder();
    double total = 0;

    for (Integrante i : integrantes) {
      if (i instanceof Personal p) {
        double salario = p.calcularSalario();
        total += salario;
        resultado.append(p.getNombre())
          .append(" ")
          .append(p.getApellido())
          .append(" (")
          .append(p.getCategoria())
          .append("): ")
          .append((long) salario)
          .append(" galeones\n");
      }
    }

    resultado.append("El gasto de Hogwarts en personal es de ")
      .append((long) total)
      .append(" galeones");
    return resultado.toString();
  }
}
