package e1;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import org.junit.jupiter.api.Test;

import e1.integrantes.Conserje;
import e1.integrantes.Docente;
import e1.integrantes.Estudiante;
import e1.integrantes.Fantasma;
import e1.integrantes.Guardabosque;

class ColegioTest {

  private Colegio ejemplo () {
    Colegio colegio = new Colegio();

    Estudiante hermione = new Estudiante();
    hermione.setNombre("Hermione");
    hermione.setApellido("Granger");
    hermione.setCasa(Casa.GRYFFINDOR);
    hermione.setHorrocruxes(3);

    Fantasma baron = new Fantasma();
    baron.setNombre("Barón");
    baron.setApellido("Sanguinario");
    baron.setCasa(Casa.SLYTHERIN);
    baron.setHorrocruxes(1);

    Guardabosque hagrid = new Guardabosque();
    hagrid.setNombre("Rubeus");
    hagrid.setApellido("Hagrid");
    hagrid.setHorrocruxes(2);
    hagrid.setNocturnidad(true);

    Docente mcgonagall = new Docente();
    mcgonagall.setNombre("Minerva");
    mcgonagall.setApellido("McGonagall");
    mcgonagall.setAsignatura(Asignatura.TRANSFORMACIONES);
    mcgonagall.setHorrocruxes(1);

    Docente snape = new Docente();
    snape.setNombre("Severus");
    snape.setApellido("Snape");
    snape.setAsignatura(Asignatura.DEFENSA);
    snape.setHorrocruxes(2);

    Conserje filch = new Conserje();
    filch.setNombre("Argus");
    filch.setApellido("Filch");
    filch.setHorrocruxes(0);
    filch.setNocturnidad(true);

    colegio.anadirIntegrante(hermione);
    colegio.anadirIntegrante(baron);
    colegio.anadirIntegrante(hagrid);
    colegio.anadirIntegrante(mcgonagall);
    colegio.anadirIntegrante(snape);
    colegio.anadirIntegrante(filch);

    return colegio;
  }

  @Test
  void imprimirRecompensas () {
    String esperado = """
            Hermione Granger (Estudiante de Gryffindor, 3 horrocruxes): 270.0 galeones
            Barón Sanguinario (Fantasma de Slytherin, 1 horrocruxes): 160.0 galeones
            Rubeus Hagrid (Guardabosques, 2 horrocruxes): 150.0 galeones
            Minerva McGonagall (Docente de Transformaciones, 1 horrocruxes): 50.0 galeones
            Severus Snape (Docente de Defensa, 2 horrocruxes): 75.0 galeones
            Argus Filch (Conserje, 0 horrocruxes): 0.0 galeones
            La recompensa total del Colegio Hogwarts es de 705.0 galeones""";

    assertEquals(esperado, ejemplo().imprimirRecompensas());
  }

  @Test
  void imprimirSalarios () {
    String esperado = """
            Rubeus Hagrid (Guardabosques): 180 galeones
            Minerva McGonagall (Docente de Transformaciones): 400 galeones
            Severus Snape (Docente de Defensa): 500 galeones
            Argus Filch (Conserje): 160 galeones
            El gasto de Hogwarts en personal es de 1240 galeones""";

    assertEquals(esperado, ejemplo().imprimirSalarios());
  }

  @Test
  void asignaturaConDocenteUnico () {
    Colegio colegio = ejemplo();
    Docente otro = new Docente();
    otro.setAsignatura(Asignatura.DEFENSA);
    assertThrows(IllegalArgumentException.class,
      () -> colegio.anadirIntegrante(otro)
    );

    Docente pociones = new Docente();
    pociones.setAsignatura(Asignatura.POCIONES);
    colegio.anadirIntegrante(pociones);
  }

  @Test
  void colegioVacio () {
    Colegio colegio = new Colegio();
    assertEquals("La recompensa total del Colegio Hogwarts es de 0.0 galeones",
      colegio.imprimirRecompensas()
    );
    assertEquals("El gasto de Hogwarts en personal es de 0 galeones",
      colegio.imprimirSalarios()
    );
  }
}
