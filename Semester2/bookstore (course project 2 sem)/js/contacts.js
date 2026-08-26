document.addEventListener("DOMContentLoaded", () => {
  const form = document.getElementById("contact-form");
  if (!form) return;

  const btn = form.querySelector('[type="submit"]');
  const defaultBtnText = btn.textContent.trim();

  form.addEventListener("submit", (e) => {
    e.preventDefault();
    btn.textContent = "Отправлено";
    btn.disabled = true;

    form.querySelectorAll(".input--error").forEach((el) => el.classList.remove("input--error"));

    const invalid = [...form.querySelectorAll("[required]")].filter((field) => {
      if (field.type === "checkbox") return !field.checked;
      return !field.value.trim();
    });

    if (invalid.length) {
      Toast.show("Заполните все обязательные поля", "error");
      btn.textContent = defaultBtnText;
      btn.disabled = false;
      return;
    }

    setTimeout(() => {
      Toast.show("Сообщение отправлено! Мы свяжемся с вами в ближайшее время.", "success", 5000);
      form.reset();
      btn.textContent = defaultBtnText;
      btn.disabled = false;
    }, 1200);
  });
});
